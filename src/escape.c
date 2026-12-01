#include <ncurses.h>

#include "environment.h"
#include "escape.h"

extern struct environment env;

static void cursor_up(char** sequence) {
	int x = 0, y = 0;
	displayFrameGetCursor(env.frames.frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (0 < y - (n ? n : (n = 1))) {
		displayFrameSetCursor(env.frames.frame, x, y - n);
	}
}
static void cursor_down(char** sequence) {
	int x = 0, y = 0;
	displayFrameGetCursor(env.frames.frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (y + (n ? n : (n = 1)) < env.frames.frame->height) {
		displayFrameSetCursor(env.frames.frame, x, y + n);
	}
}
static void cursor_forward(char** sequence) {
	int x = 0, y = 0;
	displayFrameGetCursor(env.frames.frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (x + (n ? n : (n = 1)) < env.frames.frame->width) {
		displayFrameSetCursor(env.frames.frame, x + n, y);
	}
}
static void cursor_back(char** sequence) {

	int x = 0, y = 0;
	displayFrameGetCursor(env.frames.frame, &x, &y);
	long n = parseNum(*sequence, sequence);
	if (0 < x - (n ? n : (n = 1))) {
		displayFrameSetCursor(env.frames.frame, x - n, y );
	}
}
static void cursor_next_line(char** sequence) {
	long n = parseNum(*sequence, sequence);
	while (n) {
		displayFrameNextLine( env.frames.frame );
		n--;
	}
}
static void cursor_previous_line(char** sequence) {
	int y = 0;
	displayFrameGetCursor(env.frames.frame, NULL, &y);
	long n = parseNum(*sequence, sequence);
	if (y - (n ? n : (n = 1)) < env.frames.frame->height) {
		displayFrameSetCursor( env.frames.frame, 0, y - n);
	}
}
static void cursor_horisontal_abs(char** sequence) {
	int y = 0;
	displayFrameGetCursor(env.frames.frame, NULL, &y);
	long n = parseNum(*sequence, sequence);
	displayFrameSetCursor(env.frames.frame, MAX(n, env.frames.frame->width), y);
}
static void cursor_position(char** sequence) {
	long x = CLAMP(parseNum(*sequence, sequence), 1, env.frames.frame->width) - 1;
	long y = CLAMP(parseNum(*sequence, sequence), 1, env.frames.frame->height) - 1;

	displayFrameSetCursor(env.frames.frame, x, y);
}
static void erase_data(char** sequence) {
	long mode = parseNum(*sequence, sequence);
	switch (mode) {
	case 0:
		frameClear ( env.frames.frame );
		break;
	case 1: {
			for (int y = 0; y < env.frames.frame->height; y++ ) {
				for (int x = 0; x < env.frames.frame->width; x++) {
					displayFrameSetAt(env.frames.frame, x, y, ' ');		
				}
			}
		}
		break;
	case 2: default:
		frameClear ( env.frames.frame );
		displayFrameSetCursor(env.frames.frame, 0, 0);
		break;
	}
}
static void erase_line(char** sequence)
{
	long line = parseNum(*sequence, sequence);
	displayFrameClearLine( env.frames.frame, line );
}
static void select_graphic_rendition(char** sequence)
{
	char* ptr = *sequence;
	do {
		long mode = parseNum(*sequence, sequence);
		switch (mode) {
		case 0:
			displayFrameSGRDisableAtCursor(env.frames.frame, ~A_NORMAL);
			attrset(A_NORMAL);
			break;
		case 1:
			attron(A_BOLD);
			break;
		case 2:
			attron(A_DIM);
			break;
		case 3:
			attron(A_ITALIC);
			break;
		case 4:
			attron(A_UNDERLINE);
			break;
		case 5: case 6:
			attron(A_BLINK);
			break;
		case 7:
			attron(A_REVERSE);
			break;
		case 8:
			attron(A_INVIS);
			break;
		case 21:
			attroff(A_BOLD);
			break;
		case 22:
			attroff(A_DIM);
			break;
		case 23:
			attroff(A_ITALIC);
			break;
		case 24:
			attroff(A_UNDERLINE);
			break;
		case 25:
			attroff(A_BLINK);
			break;
		case 27:
			attroff(A_REVERSE);
			break;
		case 28:
			attroff(A_INVIS);
			break;
		}
	} while (*sequence != ptr);
}
static void save_cursor_position(char** sequence) {}
static void restore_cursor_position(char** sequence) {}