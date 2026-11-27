#include <stdlib.h>
#include <ctype.h>
#include <signal.h>
#include <string.h>

#include <ncurses.h>

#include "opt/opt.h"
#include "modes.h"

#include "shell/display.h"
#include "shell/catch.h"



volatile int working = 1;
int subprog_working = 0;

extern struct _Mode_* modes;
static int mode = 0;

struct Options options;


FILE* buffer = NULL;
FILE* output = NULL;
char* cmdbuff = NULL;
char* linebuff = NULL;

long length;
void sig_proc ( int signal )
{
	working = 0;
}

int main ( int argc, const char* const argv [ ] ) {
	signal ( SIGINT, sig_proc );
	buffer = tmpfile();
	options = parseOptions ( argc, argv );

	displayInit ( );
	linebuff = malloc(COLS);
	while ( working ) {
		if ( displayChanged ( ) ) {
			displayClear ( );
		}
		if (output == NULL) {
			int c = getch ( );
			if ( c != ERR ) {
				if ( c == 3 ) {
					working = 0;
				}
				if ( isprint ( c ) ) {
					displayPutChar ( c );
					fputc(c, buffer);
				}
				switch ( c ) {
					case '\n': case KEY_ENTER:
					displayNextLine ( );
					length = ftell(buffer);
					rewind(buffer);

					cmdbuff = malloc(1 + length);
					if ( cmdbuff ) {
						fread(cmdbuff, 1, length, buffer);
						cmdbuff[length] = '\0';
						output = popen(cmdbuff, "r");
						free(cmdbuff);
						cmdbuff = NULL;
						if (output != NULL) {
							subprog_working = 1;
						}
					}
					fclose(buffer);
					buffer = tmpfile();
				}
			}
		}
		else {
			while (fgets(linebuff, COLS, output) != NULL) {
				for ( int i = 0; linebuff[i] != '\0'; i++ ) {
					if ( linebuff[i] == '\n' ) {
						displayNextLine( );
					} else if ( isprint ( linebuff [ i ] )) {
						displayPutChar ( linebuff [ i ] );
					}
				}
				displaySwapBuffers ( );
			}
			subprog_working = 0;
			pclose ( output );
			output = NULL;
			
		}
		displaySwapBuffers ( );
	}
	free( linebuff );
	if ( buffer ) fclose ( buffer );
	displayTerminate ( );
	return 0;
}