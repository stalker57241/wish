#ifndef _SHELL_DISPLAY_H
#define _SHELL_DISPLAY_H

#include <ncurses.h>

#include "frame.h"


#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus */
int displayInit ( void );
void displayTerminate ( void );

int displayChanged ( void );

void displaySwapBuffers ( void );
void displayClear ( void );
void displayPutChar ( char chr );

void displayFrameWind ( Frame* frame );
void displayFrameNextLine ( Frame* frame );
void displayReset ( void );

void displayFrameClearLine( Frame* frame, unsigned short y );

enum DisplayFrameCallback {
    /*! callback view: `void (*onset)(Frame* frame, int* cx, int* cy)` */
    DISPLAY_FRAME_ON_SET_CELL,
    DISPLAY_FRAME_ON_SET_CELL_CURSOR,
};

Frame* displaySpawnFrame(
    unsigned short offx, 
    unsigned short offy, 
    unsigned short w, 
    unsigned short h
);
void displayFrameSetActive( Frame* frame);

void displayFrameSetCallback(Frame* frame, enum DisplayFrameCallback callback, void* cbk);

void displayFrameGetCursor(Frame* frame, unsigned short* cx, unsigned short* cy);
void displayFrameSetCursor(Frame* frame, unsigned short cx, unsigned short cy);

void displayFrameSetAt(Frame* frame, unsigned short x, unsigned short y, char c);
void displayFrameSetAtCursor(Frame* frame, char c);

void displayFrameSGREnableAtCursor(Frame* frame, attr_t bitfield);
void displayFrameSGRDisableAtCursor(Frame* frame, attr_t bitfield);
#ifdef __cplusplus
}
#endif /*__cplusplus */

#endif /* _SHELL_DISPLAY_H */