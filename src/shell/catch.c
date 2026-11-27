#include "catch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* catchStdout( int count ) {
	char* buffer = malloc(count);
	memset(buffer, 0, count);
	fread(buffer, 1, count, stdout);
}
char* catchStderr( int count ) {
	char* buffer = malloc(count);
	memset(buffer, 0, count);
	fread(buffer, 1, count, stderr);
}
char* catchStdin ( int count ) {
	char* buffer = malloc(count);
	memset(buffer, 0, count);
	fread(buffer, 1, count, stdin);
}
