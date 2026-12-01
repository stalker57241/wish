#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "display.h"
#include "frame.h"

static int height;
static Frame* screen_frame;
static WINDOW* window;
static int changed = 0;
static int blink = 1;
static int blinking = 1;
static int tick = 128;


static struct FrameNode {
	Frame* sgr;
	Frame* frame;
	unsigned short x , y;
	unsigned short cursorx, cursory;
	void (*onset)(Frame* frame, unsigned short x, unsigned short y, char* c);
	void (*onsetcursor)(Frame* frame, unsigned short* cx, unsigned short* cy, char* c);
	struct FrameNode* inner;
	struct FrameNode* next;
}* root = NULL;
static int frame_count = 0;
static int active_frame = -1;

static struct FrameNode* getFrameNode(Frame* frame)
{
	if (!frame) return NULL;
	if (!root) return NULL;
	if (!root->frame) return NULL;
	struct FrameNode* f = root;
	while (f && f->frame != frame) {
		f = f->next;
	}
	if (!f || f->frame != frame) {
		return NULL;
	}
	return f;
}
static int getFrameIndex(Frame* frame)
{
	if (!frame) return -1;
	int idx = 0;
	struct FrameNode* f = root;
	while (f->frame != frame) {
		f = f->next;
		idx ++;
	}
	if (f->frame != frame) {
		return -1;
	}
	return idx;
}
int displayInit ( void )
{
	window = initscr ( );
	noecho ( );
	curs_set(1);
	keypad( window, FALSE );
	nodelay ( window, TRUE );
	start_color();
	use_default_colors();
	height = LINES;
	screen_frame = spawnFrame ( COLS, LINES );
	return 1;
}
void displayTerminate ( void )
{
	delwin ( window );
	endwin ( );
}
int displayChanged ( void )
{
	return changed;
}
void displayReset ( void )
{
	for ( int y = 0; y < screen_frame->height; y++ ) {
		for ( int x = 0; x < screen_frame->width; x++ ) {
			screen_frame->buffer [ IDX ( x, y, screen_frame->width, screen_frame->height ) ] = '\0';
		}
	}
	changed = 1;
}
void displaySwapBuffers ( void )
{
	for (struct FrameNode* node = root; node; node = node->next) {
		framePut(screen_frame, node->frame, node->x, node->y);
	}
	for ( int _y = 0; _y < screen_frame->height; _y++ ) {
		for ( int _x = 0; _x < screen_frame->width; _x++ ) {
			mvwprintw ( window, _y, _x, "%c",
				screen_frame->buffer [ IDX ( _x, _y, screen_frame->width, screen_frame->height ) ] + ' '
			);
			blink = !blink;
		}
	}
	struct FrameNode* node = root;
	int idx = active_frame;
	while (idx--) node = node->next;
	move(
		node->y + node->cursory,
		node->x + node->cursorx
	);
	changed = 0;
}
void displayClear ( void )
{
	wclear ( window );
	wrefresh ( window );
}
void displayFrameWind ( Frame* frame )
{
	struct FrameNode* node = getFrameNode(frame);
	if ( node ) {		
		if (frame->height <= 1 || frame->width <= 0) return;
	
		memmove(frame->buffer,
			frame->buffer + frame->width,
			(size_t)(frame->height - 1) * frame->width
		);
			
		memset(frame->buffer + (size_t)(frame->height - 1) * frame->width, 0, (size_t) frame->width);
			
		node->y = 0;
		node->x = 0;
		changed = 1;
	}
}
void displayFrameNextLine ( Frame* frame )
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		node->cursorx = 0;
		if ( node->cursory + 1 == node->frame->height ) {
			displayFrameWind ( frame );
		}
		else {
			node->cursory += 1;
		}
	}
}
void displayFrameClearLine( Frame* frame, unsigned short _y )
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		memset(
			screen_frame->buffer + IDX(
				0,
				_y,
				screen_frame->width,
				screen_frame->height
			),
			0,
			screen_frame->width
		);
	}
}

Frame* displaySpawnFrame(
	unsigned short offx, 
	unsigned short offy, 
	unsigned short w, 
	unsigned short h
) {
	struct FrameNode* node = calloc(1, sizeof(struct FrameNode));
	node->frame = spawnFrame(w, h);
	node->sgr = spawnFrame(w, h);
	node->x = offx;
	node->y = offy;
	node->onset = NULL;
	node->onsetcursor = NULL;
	node->inner = NULL;
	node->next = root;
	root = node;
	if (frame_count == 0) {
		active_frame = 0;
	}
	frame_count += 1;
	return node->frame;
}

void displayFrameSetActive( Frame* frame)
{
	active_frame = getFrameIndex(frame);
}

void displayFrameSetCallback(Frame* frame, enum DisplayFrameCallback callback, void* cbk)
{
	struct FrameNode* node = getFrameNode(frame);
	if (!frame) return;
	switch (callback) {
	case DISPLAY_FRAME_ON_SET_CELL:
		node->onset = cbk;
		break;
	case DISPLAY_FRAME_ON_SET_CELL_CURSOR:
		node->onsetcursor = cbk;
		break;
	default:
		fprintf( stderr, "Failed to setup callback. Callback slot not found.");
	}
}
void displayFrameGetCursor(Frame* frame, unsigned short* cx, unsigned short* cy)
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		if (cx) *cx = node->cursorx;
		if (cy) *cy = node->cursory;
	}
}
void displayFrameSetCursor(Frame* frame, unsigned short cx, unsigned short cy)
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		node->cursorx = cx;
		node->cursory = cy;
	}
}
void displayFrameSetAtCursor(Frame* frame, char c)
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		if (frame->width < node->cursorx || frame->height < node->cursory) return;
		frameSetCell(frame, node->cursorx, node->cursory, c - ' ');
		if (node->onsetcursor) node->onsetcursor(
			frame,
			&node->cursorx,
			&node->cursory,
			frame->buffer + IDX(node->cursorx, node->cursory, node->frame->width, node->frame->height)
		);
	}
}

void displayFrameSetAt(Frame* frame, unsigned short x, unsigned short y, char c)
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		frameSetCell(frame, x, y, c - ' ');
		if (node->onset) node->onset(
			frame,
			x,
			y,
			frame->buffer + IDX(node->cursorx, node->cursory, node->frame->width, node->frame->height)
		);
	}
}

void displayFrameSGREnableAtCursor(Frame* frame, attr_t bitfield)
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		node->sgr->buffer[IDX(node->cursorx, node->cursory, node->sgr->width, node->sgr->height)] |= bitfield;
	}
}

void displayFrameSGRDisableAtCursor(Frame* frame, attr_t bitfield)
{
	struct FrameNode* node = getFrameNode(frame);
	if (node) {
		node->sgr->buffer[IDX(node->cursorx, node->cursory, node->sgr->width, node->sgr->height)] &= ~bitfield;
	}
}
