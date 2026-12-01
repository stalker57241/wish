#include <stdlib.h>
#include <string.h>
#include "shell/frame.h"
#include "shell/display.h"
#include "environment.h"
#include "builtin.h"

extern struct environment env;


int __exit(int argc, char** argv) {
    env.working = 0;
    env.status = argc > 1 ? strtol(argv[1], NULL, 10) : 0;
    return 0;
}

int __clear(int argc, char** argv) {

		frameClear( env.frames.frame );
		displayFrameSetCursor(env.frames.frame, 0, 0);
}