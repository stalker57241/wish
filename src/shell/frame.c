#include "frame.h"
#include <stdlib.h>
#include <string.h>

struct shell_frame* spawnFrame ( unsigned short width, unsigned short height )
{
	struct shell_frame* frame = NULL;
	unsigned int size = ( unsigned int ) width * ( unsigned int ) height;

	if ( !size ) goto ret;

	frame = malloc ( sizeof ( struct shell_frame ) + size );

	if ( !frame ) goto ret;

	* ( unsigned short* ) &frame->width = width;
	* ( unsigned short* ) &frame->height = height;

	memset ( frame->buffer, 0, size );

ret:	return frame;
}

void killFrame ( struct shell_frame* frame )
{
	free ( frame );
}

void setCell ( struct shell_frame* frame, unsigned short x, unsigned short y, char chr )
{
	if ( frame->width < x || frame->height < y ) return;
	if ( frame->width * frame->height < x * y ) return;
	frame->buffer [ IDX ( x, y, frame->width, frame->height ) ] = chr;
}

void frameClear ( struct shell_frame* frame ) {
	memset ( frame->buffer, 0, frame->width * frame->height );
}
