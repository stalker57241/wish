#include <signal.h>

#include "opt/opt.h"
#include "modes.h"

#include "shell/display.h"
#include "shell/catch.h"

volatile int working = 1;

extern struct _Mode_* modes;
static int mode = 0;

struct Options options;

void sig_proc(int signal)
{
	working = 0;
}

int main(int argc, const char* const argv[]) {
	signal(SIGINT, sig_proc);
	options = parseOptions(argc, argv);

	displayInit();
	
	while ( working ) {
		displayClear();
		char* buffer = catchStdin(1);
		displaySwapBuffers();
	}

	displayTerminate();
	return 0;
}