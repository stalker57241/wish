#ifndef _ENVIRONMENT_H
#define _ENVIRONMENT_H

#include <stdio.h>

#include "shell/frame.h"
#include <limits.h>


#define ARGV_MAX 64

struct environment {
	volatile int working:1;
	char path[PATH_MAX];
	int status:1;
	unsigned short width, height;
	struct {
		int escape:1;
		int bracket:1;
	} state;
	int mode;
	char* argv[ARGV_MAX];
	struct {
		Frame* frame;
		Frame* menubar;
		Frame* cmdframe;
	} frames;

	FILE* log;
};

void changeDir(struct environment* env, char* dir);

#endif // !_ENVIRONMENT_H