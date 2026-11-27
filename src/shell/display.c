#include <ncurses.h>

#include "display.h"
#include "frame.h"

struct shell_frame* screen_frame;
static WINDOW* window;
unsigned short x = 0, y = 0;

int displayInit( void )
{
	window = initscr();
	screen_frame = spawnFrame(COLS, LINES);
}

void displayTerminate( void )
{
	delwin(window);
	endwin();
}

void displaySwapBuffers( void )
{
	for (int y = 0; y < screen_frame->height; y++) {
		for (int x = 0; x < screen_frame->width; x++) {
			mvwprintw(window, y, x, "%c",
				screen_frame->buffer[IDX(x, y, screen_frame->width, screen_frame->height)]
			);
		}
	}
}
void displayClear( void )
{
	wclear(window);
	wrefresh(window);
}

void displayPutChar( char chr ) {

}