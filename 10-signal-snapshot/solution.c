#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <sys/signalfd.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1);
    sigaddset(&set, SIGTERM);
    if (sigprocmask(SIG_BLOCK, &set, NULL) < 0) {
        return 1;
    }
    int fd = signalfd(-1, &set, 0);
    if (fd < 0 || printf("%ld\n", (long)getpid()) < 0 || fflush(stdout) == EOF) {
        return 1;
    }

    unsigned long long i = 0;
    for (;;) {
        struct signalfd_siginfo s;
        ssize_t n = read(fd, &s, sizeof(s));
        if (n < 0 && errno == EINTR) {
            continue;
        }
        if (n != (ssize_t)sizeof(s)) {
            return 1;
        }
        if (s.ssi_signo == SIGTERM) {
            return close(fd) < 0;
        }
        if (printf("%llu\n", ++i) < 0 || fflush(stdout) == EOF) {
            return 1;
        }
    }
}
