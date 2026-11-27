#include <ncurses.h>

#include "display.h"
#include "frame.h"

static int height;
static struct shell_frame* screen_frame;
static WINDOW* window;
static unsigned short x = 0, y = 0;
static int changed = 0;

int displayInit ( void )
{
	window = initscr ( );
	noecho ( );
	nodelay ( window, TRUE );
	height = LINES;
	screen_frame = spawnFrame ( COLS, LINES + 1 );
}

void displayTerminate ( void )
{
	delwin ( window );
	endwin ( );
}
int displayChanged ( void ) {
	return changed;
}
void displaySwapBuffers ( void )
{
	for ( int y = 0; y < screen_frame->height; y++ ) {
		for ( int x = 0; x < screen_frame->width; x++ ) {
			mvwprintw ( window, y, x, "%c",
				screen_frame->buffer [ IDX ( x, y, screen_frame->width, screen_frame->height ) ]
			 );
		}
	}
	changed = 0;
}
void displayClear ( void )
{
	wclear ( window );
	wrefresh ( window );
}
void displayWind ( void ) {
	frameClear ( screen_frame );
	x = 0, y = 0;
	for ( int y = 1; y < height + 1; y++ ) {
		for ( int x = 0 ; x < screen_frame->width; x++ ) {
			displayPutChar ( screen_frame->buffer [ IDX ( x, y, screen_frame->width, screen_frame->height ) ] );
		}
	}
}
void displayNextLine ( void ) {
	x = 0;
	y += 1;
	if ( y > height ) {
		displayWind ( );
	}
}
void displayPutChar ( char chr ) {
	screen_frame->buffer [ IDX ( x, y, screen_frame->width, screen_frame->height ) ] = chr;
	x += 1;
	if ( x > screen_frame->width ) {
		displayNextLine ( );
	}
	changed = 1;
}