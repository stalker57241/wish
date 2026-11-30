#include "environment.h"
#include "modes.h"
#include <stdlib.h>
#include <string.h>


char* makeMenubar(struct environment* env) {
	char* line = calloc(env->width, sizeof(char));
	sprintf(line + 1, "%s", getModeName(env->mode));
	long pathlen = strlen(env->path);
	if (pathlen > (env->width >> 1)) {
		sprintf(line + (env->width >> 1), "%s", (env->path + pathlen - (env->width >> 1)));
	} else {
		sprintf(line + env->width - pathlen, "%s", env->path);
	}
	return line;
}