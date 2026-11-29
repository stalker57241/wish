#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include <ncurses.h>

#include "execute.h"
#include "opt/opt.h"
#include "modes.h"

#include "shell/display.h"
#include "escape.h"
#include "shell/frame.h"

#define ARGV_MAX 64

#define SEQUENCE_BUFFER_CAPACITY 32
#define MAX(a, b) (a) > (b) ? (a) : (b)
#define MIN(a, b) (a) < (b) ? (a) : (b)
#define CLAMP(x, a, b) MIN(MAX(x, a), b)

volatile int working = 1;
int status = 0;

static const char* argv[64];
static struct {
	struct process proc;
	unsigned int out_open:1;
	unsigned int err_open:1;
	unsigned int active:1;
} runtime_state;

extern struct _Mode_* modes;
static int mode = 0;

int __exit(int argc, char** argv);
int __clear(int argc, char** argv);

static struct {
	const int mode;
	const char* progname;
	int (*const fn)(int argc, char** argv);
} builtin_callbacks[] = {
	/*	  MODE			"name"		fn		*/
	/* ACTION */
	{ MODE_ACTION,	"q",		__exit },
	{ MODE_ACTION,	"quit",		__exit },
	{ MODE_ACTION,	"c",		__clear },
	{ MODE_ACTION,	"clear",	__clear },
	/* COMMAND */
	{ MODE_COMMAND,	"exit",		__exit },
	{ MODE_COMMAND,	"clear",	__clear },
};

struct Options options;
struct State {
	bool escape:1;
	bool bracket;
} state;
struct EscapeSequence {
	char* sequence, * ptr;
	char terminal;
} seq;

Frame* frame = NULL;
Frame* menubar = NULL;
Frame* cmdframe = NULL;

static FILE* buffer = NULL;
static char* cmdbuff = NULL;

static FILE* log = NULL;

long length;
void sig_proc ( int signal )
{
	working = 0;
}

bool isEscapeEnd(int chr) {
	return chr > 0x40 && chr < 0x7e;
}
bool isColon(int chr) {
	return chr == ':';
}
long parseNum(char* sequence, char** end) {
	return strtol(sequence, end, 10);
}
static void cursor_up(char** sequence) {
	int x = 0, y = 0;
	displayFrameGetCursor(frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (0 < y - (n ? n : (n = 1))) {
		displayFrameSetCursor(frame, x, y - n);
	}
}
static void cursor_down(char** sequence) {
	int x = 0, y = 0;
	displayFrameGetCursor(frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (y + (n ? n : (n = 1)) < frame->height) {
		displayFrameSetCursor(frame, x, y + n);
	}
}
static void cursor_forward(char** sequence) {
	int x = 0, y = 0;
	displayFrameGetCursor(frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (x + (n ? n : (n = 1)) < frame->width) {
		displayFrameSetCursor(frame, x + n, y);
	}
}
static void cursor_back(char** sequence) {

	int x = 0, y = 0;
	displayFrameGetCursor(frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (0 < x - (n ? n : (n = 1))) {
		displayFrameSetCursor(frame, x - n, y );
	}
}
static void cursor_next_line(char** sequence) {
	long n = parseNum(*sequence, sequence);
	while (n) {
		displayFrameNextLine( frame );
		n--;
	}
}
static void cursor_previous_line(char** sequence) {
	int y = 0;
	displayFrameGetCursor(frame, NULL, &y);
	long n = parseNum(*sequence, sequence);
	if (y - (n ? n : (n = 1)) < frame->height) {
		displayFrameSetCursor( frame, 0, y - n);
	}
}
static void cursor_horisontal_abs(char** sequence) {
	int y = 0;
	displayFrameGetCursor(frame, NULL, &y);
	long n = parseNum(*sequence, sequence);
	displayFrameSetCursor(frame, MAX(n, frame->width), y);
}
static void cursor_position(char** sequence) {
	long x = CLAMP(parseNum(*sequence, sequence), 1, frame->width) - 1;
	long y = CLAMP(parseNum(*sequence, sequence), 1, frame->height) - 1;

	displayFrameSetCursor(frame, x, y);
}
static void erase_data(char** sequence) {
	long mode = parseNum(*sequence, sequence);
	switch (mode) {
	case 0:
		frameClear ( frame );
		break;
	case 1: {
			for (int y = 0; y < frame->height; y++ ) {
				for (int x = 0; x < frame->width; x++) {
					displayFrameSetAt(frame, x, y, ' ');		
				}
			}
		}
		break;
	case 2: default:
		frameClear ( frame );
		displayFrameSetCursor(frame, 0, 0);
		break;
	}
}
static void erase_line(char** sequence)
{
	long line = parseNum(*sequence, sequence);
	displayFrameClearLine( frame, line );
}
static void select_graphic_rendition(char** sequence)
{
	char* ptr;
	do {
		long mode = parseNum(*sequence, &ptr);
		switch (mode) {
		case 0:
			attrset(0);
		}
		*sequence = ptr;
	} while (*sequence != ptr);
	
}
static void save_cursor_position(char** sequence) {}
static void restore_cursor_position(char** sequence) {}

static void (*const actions[])(char**) = {
	[CURSOR_UP - CURSOR_UP] = cursor_up,
	[CURSOR_DOWN - CURSOR_UP] = cursor_down,
	[CURSOR_FORWARD - CURSOR_UP] = cursor_forward,
	[CURSOR_BACK - CURSOR_UP] = cursor_back,
	[CURSOR_NEXT_LINE - CURSOR_UP] = cursor_next_line,
	[CURSOR_PREVIOUS_LINE - CURSOR_UP] = cursor_previous_line,
	[CURSOR_HORISONTAL_ABS - CURSOR_UP] = cursor_horisontal_abs,
	[CURSOR_POSITION - CURSOR_UP] = cursor_position,
	[ERASE_DATA - CURSOR_UP] = erase_data,
	[ERASE_LINE - CURSOR_UP] = erase_line,
};
static void (*const additional_actions[])(char**) = {
	[SELECT_GRAPHIC_RENDITION - SELECT_GRAPHIC_RENDITION] = select_graphic_rendition,
	[SAVE_CURSOR_POSITION - SELECT_GRAPHIC_RENDITION] = save_cursor_position,
	[RESTORE_CURSOR_POSITION - SELECT_GRAPHIC_RENDITION] = restore_cursor_position,
};
static int isSupportedEscape(char terminal){
	if (terminal == CURSOR_UP) 						return 0;
	else if (terminal == CURSOR_DOWN) 				return 0;
	else if (terminal == CURSOR_FORWARD) 			return 0;
	else if (terminal == CURSOR_BACK) 				return 0;
	else if (terminal == CURSOR_NEXT_LINE) 			return 0;
	else if (terminal == CURSOR_PREVIOUS_LINE) 		return 0;
	else if (terminal == CURSOR_HORISONTAL_ABS) 	return 0;
	else if (terminal == CURSOR_POSITION) 			return 0;
	else if (terminal == ERASE_DATA) 				return 0;
	else if (terminal == ERASE_LINE) 				return 0;
	else if (terminal == SELECT_GRAPHIC_RENDITION) 	return 1;
	else if (terminal == SAVE_CURSOR_POSITION) 		return 1;
	else if (terminal == RESTORE_CURSOR_POSITION) 	return 1;
	else 											return -1;
}
void parseEscape() {
	int buffer = isSupportedEscape(seq.terminal);
	seq.ptr = seq.sequence;
	if ( buffer >= 0 ) {
		((void (*const *const[])(char**)) {actions, additional_actions }
			[buffer]
		)[
			seq.terminal - (buffer == 0 ? CURSOR_UP : SELECT_GRAPHIC_RENDITION)
		](
			&seq.ptr
		);
	}
	if (seq.sequence) free(seq.sequence);
	seq.sequence = NULL;
	seq.ptr = NULL;
	seq.terminal = '\0';
}

void escapeSeqPush(int chr) {
	if ( seq.sequence == NULL ) {
		seq.sequence = calloc(SEQUENCE_BUFFER_CAPACITY, sizeof(char));
		seq.ptr = seq.sequence;
		seq.terminal = '\0';
	}
	if ( isEscapeEnd(chr) ) {
		seq.terminal = chr;
	}
	else if ( isColon(chr)) {
		free(seq.sequence);
		seq.sequence = NULL;
		seq.ptr = NULL;
		state.bracket = 0;
		state.escape = 0;
		seq.terminal = '\0';
	} else {
		*seq.ptr++ = chr;
	}
	if (seq.terminal != '\0') {
		parseEscape();
	}
}
void logSet(Frame* frame, unsigned short x, unsigned short y, char* c) {
	fprintf(log, "FRAME: x:%hd/%hd y:%hd/%hd: %c\n", x, frame->width, y, frame->height, *c + ' ');
	fflush(log);
}
void moveCursorCmd(Frame* frame, unsigned short* cx, unsigned short* cy, char* c) {
	if (*cx < frame->width) {
		(*cx)++;
		// fprintf(log, "cx: %hd\n", *cx);
		// fflush(log);
	}
}
void moveCursorFrame(Frame* frame, unsigned short* cx, unsigned short* cy, char* c) {
	if (*cx < frame->width) {
		(*cx)++;
		// fprintf(log, "cx: %hd\n", *cx);
		// fflush(log);
	} else {
		displayFrameNextLine( frame );
	}
}
static void menubarDraw(Frame* menubar) {
	frameClear(menubar);
	frameSetLine(menubar, 0, 0, (char*) getModeName(mode));
	// fprintf( log, "mode: %s\n", getModeName(mode));
}
static void eraseCharAt(FILE* buffer, Frame* frame) {
	int x = 0, y = 0;
	displayFrameGetCursor(frame, &x, &y);
	if (x > 0) {
		// displayFrameSetCursor(frame, x - 1, y);
		long length = ftell(buffer);
		ftruncate(fileno(buffer), length - 1);
		fseek(buffer, -1, SEEK_CUR);

		displayFrameSetCursor(cmdframe, x - 1, y);
		displayFrameSetAt(cmdframe, x, y, ' ');
		// fprintf(log, "ERASE: x: %d, y: %d\n", x, y);
		fflush(log);
	}
}
int hscroll(int key) {
	if (key == KEY_RIGHT) {
		return 1;
	}
	else if (key == KEY_LEFT) {
		return -1;
	}
	return 0;
}
int sepprompt(char* line, const char** argv, char** pline) {
    int argc = 0;
    char* p = strdup(line);
    if (!p) {
        if (pline) pline = NULL;
        return 0;
    }

    char* start = p;   // сохраняем начало для освобождения

    while (*p && argc < ARGV_MAX - 1) {
        while (*p == ' ' || *p == '\t') p++;
        if (!p) break;
        argv[argc++] = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        if (*p) *p++ = '\0';
    }
    argv[argc] = NULL;
    if (pline) *pline = start;   // возвращаем начало аллокации
    return argc;

}
int builtin(int mode, int argc, char** argv) {
	for (int i = 0; i < sizeof(builtin_callbacks) / sizeof(builtin_callbacks[0]); i++) {
		if (builtin_callbacks[i].mode != mode) continue;
		if (strcmp(builtin_callbacks[i].progname, argv[0])) continue;
		return builtin_callbacks[i].fn(argc, argv);
	}
	return 1;
}
int builtinargv(int argc, char* const argv[]) {
	if (strcmp("exit", argv[0]) == 0) {
		status = argc > 1 ? strtol(argv[1], NULL, 10) : 0;
		working = 0;
		return 1;
	}
	else if (strcmp("clear", argv[0]) == 0 ) {
		frameClear( frame );
		displayFrameSetCursor(frame, 0, 0);
		return 1;
	}
	else if ( strcmp("cd", argv[0]) == 0 ) {}
	return 0;
}
void mode_normal() {
	int c = getch();
	switch (c) {
		case '!':
			displayFrameSetAtCursor(cmdframe, '!');
			mode = MODE_COMMAND;
		break;
		case ':':
			displayFrameSetAtCursor(cmdframe, ':');
			mode = MODE_ACTION;
	}
}
void mode_action() {
	int c = getch();
	if (c != ERR) {
		if (c == '\e') {
			int next = getch();
			if (next == ERR) {
				fprintf(log, "ESCAPE\n");
				frameClear(cmdframe);
				displayFrameSetCursor(cmdframe, 0, 0);
				mode = MODE_NORMAL;
			}
			else {
				ungetch(next);
			}
			return;
		}
		else if (isprint(c)) {
			fputc(c, buffer);
			displayFrameSetAtCursor(cmdframe, c);
		}
		switch (c) {
		case 127: case KEY_BACKSPACE: {
			eraseCharAt(buffer, cmdframe);
			if (frameGetCell(cmdframe, 0, 0) == ' ') {
				mode = MODE_NORMAL;
			}
		}
			break;
		case '\n': case KEY_ENTER:
			
			frameClear( cmdframe );
			displayFrameSetCursor(cmdframe, 0, 0);
			length = ftell(buffer);
			rewind(buffer);

			cmdbuff = malloc(1 + length);
			if ( cmdbuff ) {
				fread(cmdbuff, 1, length, buffer);
				cmdbuff[length] = '\0';
				char* argvbuff = NULL;
				int argc = sepprompt(cmdbuff, argv, &argvbuff);
				builtin(mode, argc, (char**) argv);
				free(cmdbuff);
				if (argvbuff) free(argvbuff);
				cmdbuff = NULL;
			}
			fclose(buffer);
			buffer = tmpfile();
			mode = MODE_NORMAL;
			break;
		}
	}
}
void mode_command() {
	int c = getch( );
	if ( c != ERR ) {
		// fprintf(log, "c: %c\n", c);
		if (c == '\e') {
			int next = getch();
			if (next == ERR) {
				frameClear(cmdframe);
				displayFrameSetCursor(cmdframe, 0, 0);
				mode = MODE_NORMAL;
			}
			else {
				ungetch(next);
			}
			
			return;
		}
		else if (isprint(c)) {
			fputc(c, buffer);
			displayFrameSetAtCursor(cmdframe, c);
		}
		switch (c) {
		case 127: case KEY_BACKSPACE:
			eraseCharAt(buffer, cmdframe);
			if (frameGetCell(cmdframe, 0, 0) == ' ') {
				mode = MODE_NORMAL;
			}
			break;
		case '\n': case KEY_ENTER:
			frameClear( cmdframe );
			displayFrameSetCursor(cmdframe, 0, 0);
			length = ftell(buffer);
			rewind(buffer);

			cmdbuff = malloc(1 + length);
			if ( cmdbuff ) {
				fread(cmdbuff, 1, length, buffer);
				cmdbuff[length] = '\0';
				int status = 0;
				char* pline = NULL;
				int argc = sepprompt(cmdbuff, argv, &pline);
				if (builtin(mode, argc, (char**) argv) == 0) {
					goto done;
				}
				status = execute(&runtime_state.proc, frameMakeWinSize(frame), argc, (char**) argv);
		done:	free(cmdbuff);
				if (pline) free(pline);
				cmdbuff = NULL;
				if (status) {
					runtime_state.active = runtime_state.err_open = runtime_state.out_open = 1;
					mode = MODE_RUNTIME;
				} else {
					mode = MODE_NORMAL;
				}
			}
			fclose(buffer);
			buffer = tmpfile();
			break;
		}
	}
}

static void printchr(int c) {
	fprintf(log, "printchr: '%#X' ('%c')\n", c, c);
	fflush(log);
	if ( c == '\n' ) {
		state.escape = 0;
		state.bracket = 0;
		displayFrameNextLine( frame );
		displaySwapBuffers ( );
	}
	else if (c == '\t' ) {
		int x = 0;
		do {
			displayFrameGetCursor(frame, &x, NULL);
			displayFrameSetAtCursor(frame, ' ');
		} while (x % 8 != 0);
	}
	else if ( c == '\r') {
		state.escape = 0;
		state.bracket = 0;
		int y = 0;
		displayFrameGetCursor(frame, NULL, &y);
		displayFrameSetCursor(frame, 0, y);
	}
	else if ( c == '\e') {
		state.escape = 1;
	}
	else if ( state.escape && state.bracket ) {
		escapeSeqPush(c);
	}
	else if ( state.escape ) {
		if (c == '[') {
			state.bracket = 1;
		}
		else {
			state.escape = 0;
		}
	}
	else if ( isprint ( c )) {
		displayFrameSetAtCursor ( frame, c );
	}
}
void mode_runtime() {
	static void (*old_sigint)(int) = NULL;
	if (!runtime_state.active) {
		mode = MODE_NORMAL;
		return;
	}
	old_sigint = signal(SIGINT, SIG_IGN);
	int ch;
	while ((ch = getch()) != ERR) {
		if (ch == KEY_RESIZE) continue;
		char byte = (char) ch;
		if (write(runtime_state.proc.in, &byte, 1) < 0) {
			break;
		}
	}
	int status[2];
	waitpoll(&runtime_state.proc, status);
	if (status[0] && runtime_state.out_open) {
		char buffer[512];
		ssize_t n = read(runtime_state.proc.out, buffer, sizeof(buffer));
        if (n > 0) {
			for (int i = 0; i < n; i++) {
				printchr(buffer[i]);
			}
        } else if (n == 0 || (n < 0 && errno == EIO)) {
            runtime_state.out_open = 0;
        }
	}
	if (status[1] && runtime_state.err_open) {
		char buffer[512];
		ssize_t n = read(runtime_state.proc.err, buffer, sizeof(buffer));
        if (n > 0) {
			for (int i = 0; i < n; i++) {
				printchr(buffer[i]);
			}
        } else if (n == 0 || (n < 0 && errno == EIO)) {
            runtime_state.err_open = 0;
        }
	}

	displaySwapBuffers();

	if (!runtime_state.out_open && !runtime_state.err_open) {
		int wstatus;
		waitpid(runtime_state.proc.pid, &wstatus, 0);
		close(runtime_state.proc.out);
		close(runtime_state.proc.err);
		runtime_state.active = 0;
		if (old_sigint) signal(SIGINT, old_sigint);
		mode = MODE_NORMAL;
	} else if (!status[0] && !status[1]) {
		napms(10);
	}
}
int main ( int argc, const char* const argv [ ] ) {
	status = 0;
	log = fopen("log", "w");
	signal ( SIGINT, sig_proc );
	buffer = tmpfile();
	options = parseOptions ( argc, argv );

	displayInit ( );
	frame = displaySpawnFrame(0, 0, COLS, LINES - 2);
	menubar = displaySpawnFrame(0, LINES -2, COLS, 1);
	cmdframe = displaySpawnFrame(0, LINES - 1, COLS, 1);
	displayFrameSetActive(cmdframe);
	displayFrameSetCallback(frame, DISPLAY_FRAME_ON_SET_CELL_CURSOR, moveCursorFrame);
	displayFrameSetCallback(cmdframe, DISPLAY_FRAME_ON_SET_CELL_CURSOR, moveCursorCmd);
	displayFrameSetCallback(frame, DISPLAY_FRAME_ON_SET_CELL, logSet);
	while ( working ) {
		if ( displayChanged ( ) ) {
			displayClear ( );
		}
		menubarDraw(menubar);
		switch (mode) {
		case MODE_NORMAL:
			mode_normal();
			break;
		case MODE_COMMAND: 
			mode_command();
			break;
		case MODE_ACTION:
			mode_action();
			break;
		case MODE_VISUAL: break;
		case MODE_RUNTIME:
			mode_runtime();
			break;
		}
		displaySwapBuffers ( );
	}
	if ( buffer ) fclose ( buffer );
	displayTerminate ( );
	fclose(log);
	return status;
}