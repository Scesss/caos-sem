#define _POSIX_C_SOURCE 200809L
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

enum { BLOCK_SIZE = 4096 };

static int dial(const char *host, const char *port) {
    struct addrinfo hints = { .ai_family = AF_UNSPEC, .ai_socktype = SOCK_STREAM };
    struct addrinfo *res;
    if (getaddrinfo(host, port, &hints, &res) != 0) {
        return -1;
    }
    int fd = -1;
    for (struct addrinfo *p = res; p != NULL; p = p->ai_next) {
        fd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (fd < 0) {
            continue;
        }
        if (connect(fd, p->ai_addr, p->ai_addrlen) == 0) {
            break;
        }
        close(fd);
        fd = -1;
    }
    freeaddrinfo(res);
    return fd;
}

static ssize_t get(int fd, void *buf, size_t n) {
    ssize_t k;
    do {
        k = read(fd, buf, n);
    } while (k < 0 && errno == EINTR);
    return k;
}

static int read_all(int fd, void *buf, size_t n) {
    char *p = buf;
    while (n > 0) {
        ssize_t k = get(fd, p, n);
        if (k <= 0) {
            return -1;
        }
        p += k;
        n -= (size_t)k;
    }
    return 0;
}

static int write_all(int fd, const void *buf, size_t n) {
    const char *p = buf;
    while (n > 0) {
        ssize_t k = write(fd, p, n);
        if (k < 0 && errno == EINTR) {
            continue;
        }
        if (k <= 0) {
            return -1;
        }
        p += k;
        n -= (size_t)k;
    }
    return 0;
}

static int echo(int fd) {
    char buf[BLOCK_SIZE], out[BLOCK_SIZE];
    for (;;) {
        ssize_t n = get(STDIN_FILENO, buf, sizeof(buf));
        if (n < 0) {
            return 1;
        }
        uint32_t len = htonl((uint32_t)n);
        uint32_t r;
        if (write_all(fd, &len, sizeof(len)) < 0 ||
            write_all(fd, buf, (size_t)n) < 0 ||
            read_all(fd, &r, sizeof(r)) < 0 || r != len) {
            return 1;
        }
        if (n == 0) {
            return 0;
        }
        if (read_all(fd, out, (size_t)n) < 0 || memcmp(buf, out, (size_t)n) != 0 ||
            write_all(STDOUT_FILENO, out, (size_t)n) < 0) {
            return 1;
        }
    }
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s HOST PORT\n", argv[0]);
        return 1;
    }

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        return 1;
    }
    int fd = dial(argv[1], argv[2]);
    if (fd < 0) {
        return 1;
    }
    int r = echo(fd);
    return close(fd) < 0 || r != 0;
}
