/* Start a private Xvfb for this process (freeglut's glutInit needs an X display).
 * Xvfb picks a free display number itself (-displayfd) and dies with us (PR_SET_PDEATHSIG).
 * Used once, from LLVMFuzzerInitialize / main; not a timer or watchdog. */
#ifndef FG_XVFB_SPAWN_H
#define FG_XVFB_SPAWN_H
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/prctl.h>
#include <fcntl.h>
#include <unistd.h>

static int fg_spawn_xvfb(void)
{
    int fds[2];
    char fdarg[16], buf[32];
    ssize_t n, got = 0;
    pid_t pid;
    if (pipe(fds) != 0) return -1;
    pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        prctl(PR_SET_PDEATHSIG, SIGKILL);
        close(fds[0]);
        snprintf(fdarg, sizeof fdarg, "%d", fds[1]);
        int devnull = open("/dev/null", 1);
        if (devnull >= 0) { dup2(devnull, 1); dup2(devnull, 2); }
        execlp("Xvfb", "Xvfb", "-displayfd", fdarg, "-screen", "0", "640x480x24",
               "-nolisten", "tcp", "-noreset", "-extension", "MIT-SHM", (char *)0);
        _exit(127);
    }
    close(fds[1]);
    while (got < (ssize_t)sizeof buf - 1 &&
           (n = read(fds[0], buf + got, sizeof buf - 1 - got)) > 0) {
        got += n;
        if (memchr(buf, '\n', got)) break;
    }
    close(fds[0]);
    if (got <= 0) return -1;
    buf[got] = 0;
    buf[strcspn(buf, "\n")] = 0;
    char disp[40];
    snprintf(disp, sizeof disp, ":%s", buf);
    setenv("DISPLAY", disp, 1);
    return 0;
}
#endif
