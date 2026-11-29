#include <stdlib.h>
#include <string.h>
#include "shell/frame.h"
#include "shell/display.h"


extern Frame* frame;
extern int working;
extern int status;

int __exit(int argc, char** argv) {
    working = 0;
    status = argc > 1 ? strtol(argv[1], NULL, 10) : 0;
    return 0;
}

int __clear(int argc, char** argv) {

		frameClear( frame );
		displayFrameSetCursor(frame, 0, 0);
}