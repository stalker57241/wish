#ifndef _SHELL_FRAME_H
#define _SHELL_FRAME_H


#include <sys/ioctl.h>


#define ROW_MAJOR

#if defined ( ROW_MAJOR )
#define IDX( x, y, width, height ) ( x ) + ( y ) * ( width )
#else 
#define IDX( x, y, width, height ) ( y ) + ( x ) * ( height )
#endif
typedef struct shell_frame {
	const unsigned short width, height;
	char buffer [ ];
} Frame;
#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus */

Frame* spawnFrame ( unsigned short width, unsigned short height );
void killFrame ( Frame* frame );

struct winsize frameMakeWinSize( struct shell_frame* frame);

char frameGetCell ( struct shell_frame* frame, unsigned short x, unsigned short y );

void frameSetCell ( Frame* frame, unsigned short x, unsigned short y, char chr );
void frameSetLine(struct shell_frame* frame, unsigned short x, unsigned short y, char* line, unsigned short len);

void frameClear ( Frame* frame );
int framePut ( Frame* frame, Frame* from, unsigned short offsetx, unsigned short offsety );

#ifdef __cplusplus
}
#endif /*__cplusplus */

#endif // !_SHELL_FRAME_H