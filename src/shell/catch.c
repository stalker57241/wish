#include "catch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* catchStdout ( int count, int* was_read ) {
	char* buffer = malloc ( count );
	int readed = 0;
	memset ( buffer, 0, count );
	readed = fread ( buffer, 1, count, stdout );
	if ( was_read ) *was_read = readed;
	return buffer;
}
char* catchStderr ( int count, int* was_read ) {
	char* buffer = malloc ( count );
	int readed = 0;
	memset ( buffer, 0, count );
	readed = fread ( buffer, 1, count, stderr );
	if ( was_read ) *was_read = readed;
	return buffer;
}
char* catchStdin ( int count, int* was_read ) {
	char* buffer = malloc ( count );
	int readed = 0;
	memset ( buffer, 0, count );
	readed = fread ( buffer, 1, count, stdin );
	if ( was_read ) *was_read = readed;
	return buffer;
}
