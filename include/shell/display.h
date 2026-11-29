#ifndef _SHELL_DISPLAY_H
#define _SHELL_DISPLAY_H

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

void displayFrameClearLine( Frame* frame, int y );

enum DisplayFrameCallback {
    /*! callback view: `void (*onset)(Frame* frame, int* cx, int* cy)` */
    DISPLAY_FRAME_ON_SET_CELL,
    DISPLAY_FRAME_ON_SET_CELL_CURSOR,
};

Frame* displaySpawnFrame(int offx, int offy, int w, int h);
void displayFrameSetActive( Frame* frame);

void displayFrameSetCallback(Frame* frame, enum DisplayFrameCallback callback, void* cbk);

void displayFrameGetCursor(Frame* frame, int* cx, int* cy);
void displayFrameSetCursor(Frame* frame, int cx, int cy);

void displayFrameSetAt(Frame* frame, int x, int y, char c);
void displayFrameSetAtCursor(Frame* frame, char c);
#ifdef __cplusplus
}
#endif /*__cplusplus */

#endif /* _SHELL_DISPLAY_H */