#include <pty.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <termios.h>
#include <unistd.h>
#include <sys/wait.h>
#include <utmp.h>
#include <poll.h>

#include "execute.h"

/*!
    \brief Executes program at argv[0] when present
    \param[out]  proc    process status    
    \param[in]   ws      winsize to config pty
    \param[in]   argc    count of args
    \param[in]   argv    args
    \returns             1 when ok, 0 when fail
*/

int execute(struct process* proc, struct winsize ws, int argc, char* argv[]) {
    if (argc < 1 || argv[0] == NULL) {
        return 0;
    }
    int master, slave;
    int errpipe[2];

    if (openpty(&master, &slave, NULL, NULL, &ws) < 0) {
        return 0;
    }
    if (pipe(errpipe) < 0) {
        close(master);
        close(slave);
        return 0;
    }
    pid_t pid = fork();
    if (pid < 0) {
        close(master);
        close(slave);
        close(errpipe[0]);
        close(errpipe[1]);
        return 0;
    }
    if (pid == 0) {
        close(master);
        close(errpipe[0]);
        login_tty(slave);
        dup2(errpipe[1], STDERR_FILENO);
        close(errpipe[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(slave);
    close(errpipe[1]);
    
    proc->pid = pid;
    proc->in = proc->out = master;
    proc->err = errpipe[0];

    return 1;
}
/*! \brief              Checks, is anything appears in stdout, or stderr
    \param[in]  proc    process data filled by execute
    \param[out] status  returns status of out and err
    \returns            1 when ok, 0 whenfail
*/
int waitpoll(const struct process* proc, int status[2]) {
    if (!proc) return 0;
    struct pollfd fds[2] = {
        { .fd = proc->out, .events = POLLIN },
        { .fd = proc->err, .events = POLLIN },
    };
    int ready = poll(fds, 2, 0);
    if (ready < 0) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        status[i] = fds[i].revents & (POLLIN | POLLHUP);
    }
    return 1;
}