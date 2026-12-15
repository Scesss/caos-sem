#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <inttypes.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char **argv) {
    int fd[2];
    if (argc < 2 || pipe(fd) < 0) {
        return 1;
    }
    pid_t p = fork();
    if (p < 0) {
        return 1;
    }
    if (p == 0) {
        close(fd[0]);
        if (fd[1] != STDOUT_FILENO) {
            int r;
            do {
                r = dup2(fd[1], STDOUT_FILENO);
            } while (r < 0 && errno == EINTR);
            if (r < 0) {
                _exit(126);
            }
            close(fd[1]);
        }
        execvp(argv[1], argv + 1);
        _exit(127);
    }

    close(fd[1]);
    char buf[4096];
    uint64_t bytes = 0;
    ssize_t n;
    for (;;) {
        n = read(fd[0], buf, sizeof(buf));
        if (n < 0 && errno == EINTR) {
            continue;
        }
        if (n <= 0) {
            break;
        }
        bytes += (uint64_t)n;
    }
    close(fd[0]);

    int st;
    pid_t r;
    do {
        r = waitpid(p, &st, 0);
    } while (r < 0 && errno == EINTR);
    if (r < 0 || n < 0) {
        return 1;
    }
    int code = WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
    return printf("%" PRIu64 " %d\n", bytes, code) < 0 || fflush(stdout) == EOF;
}
