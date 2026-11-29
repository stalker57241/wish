#ifndef _EXECUTE_H
#define _EXECUTE_H

#include <sys/ioctl.h>
#include <unistd.h>

struct process {
    pid_t pid;
    int in;
    int out;
    int err;
};

int execute(struct process* pproc, struct winsize ws,int argc, char* argv[]);
int waitpoll(const struct process* proc, int status[2]);

#endif /* _EXECUTE_H */