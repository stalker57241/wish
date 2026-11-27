#ifndef _SHELL_FRAME_H
#define _SHELL_FRAME_H

#define ROW_MAJOR

#if defined ( ROW_MAJOR )
#define IDX( x, y, width, height ) ( x ) + ( y ) * ( width )
#else 
#define IDX( x, y, width, height ) ( y ) + ( x ) * ( height )
#endif
struct shell_frame {
	const unsigned short width, height;
	char buffer [ ];
};

struct shell_frame* spawnFrame ( unsigned short width, unsigned short height );
void killFrame ( struct shell_frame* frame );

void setCell ( struct shell_frame* frame, unsigned short x, unsigned short y, char chr );
void frameClear ( struct shell_frame* frame );
#endif // !_SHELL_FRAME_H