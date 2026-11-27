#ifndef _SHELL_DISPLAY_H
#define _SHELL_DISPLAY_H

int displayInit ( void );
void displayTerminate ( void );

int displayChanged ( void );

void displaySwapBuffers ( void );
void displayClear ( void );
void displayPutChar ( char chr );

void displayWind ( void );
void displayNextLine ( void );

#endif /* _SHELL_DISPLAY_H */