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
struct winsize frameMakeWinSize( struct shell_frame* frame)
{
	return (struct winsize) {
		.ws_col = frame->width,
		.ws_row = frame->height
	};
}
void killFrame ( struct shell_frame* frame )
{
	free ( frame );
}
char frameGetCell ( struct shell_frame* frame, unsigned short x, unsigned short y )
{
	if ( frame->width < x || frame->height < y ) return '\0';
	if ( frame->width * frame->height < x * y ) return '\0';
	return frame->buffer [ IDX ( x, y, frame->width, frame->height ) ] + ' ';
}
void frameSetCell ( struct shell_frame* frame, unsigned short x, unsigned short y, char chr )
{
	if ( x >= frame->width || y >= frame->height ) return;
	if ( frame->width * frame->height < x * y ) return;
	frame->buffer [ IDX ( x, y, frame->width, frame->height ) ] = chr;
}
void frameSetLine(struct shell_frame* frame, unsigned short x, unsigned short y, char* line, unsigned short  len)
{
	if ( x > frame->width || y > frame->height ) return;
	if ( x + len > frame->width) return;
	// if ( frame->width * frame->height < x * y ) return;
	// if ( frame->width * frame->height < x * y + len) return;
	for (int i = 0; i < len; i++) {
		frame->buffer [ IDX ( x + i, y, frame->width, frame->height )] = line [ i ] - ' ';
	}
}

void frameClear ( struct shell_frame* frame ) {
	for (int i = 0; i < frame->width * frame->height; i++) {
		frame->buffer[ i ] = '\0';
	}
	// memset ( frame->buffer, 0, frame->width * frame->height );
}

/*!
 * \returns true when OK, false when failed
 */
int framePut ( struct shell_frame* frame, struct shell_frame* from, unsigned short offsetx, unsigned short offsety )
{
	if (!frame) return 0;
	if (!from) return 0;

	if ( frame->width < from->width || frame->height < from->height ) return 0;
	if ( frame->width < from->width + offsetx || frame->height < from->height + offsety) return 0;
	for (int y = 0; y < from->height; y++) {
		memcpy(
			frame->buffer + IDX ( offsetx, offsety + y, frame->width, frame->height ),
			from->buffer + IDX ( 0, y, from->width, from->height ),
			from->width
		);
	}
	return 1;
}