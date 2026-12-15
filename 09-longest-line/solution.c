#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        return 1;
    }
    int fd = open(argv[1], O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        return 1;
    }
    struct stat st;
    if (fstat(fd, &st) < 0 || !S_ISREG(st.st_mode) ||
        st.st_size < 0 || (uintmax_t)st.st_size > SIZE_MAX) {
        return 1;
    }

    size_t n = (size_t)st.st_size;
    size_t best = 0;
    size_t len = 0;
    if (n != 0) {
        const char *s = mmap(NULL, n, PROT_READ, MAP_PRIVATE, fd, 0);
        if (s == MAP_FAILED) {
            return 1;
        }
        best = 1;
        size_t line = 1;
        size_t start = 0;
        for (size_t i = 0; i < n; ++i) {
            if (s[i] == '\n') {
                if (i - start > len) {
                    best = line;
                    len = i - start;
                }
                ++line;
                start = i + 1;
            }
        }
        if (n - start > len) {
            best = line;
            len = n - start;
        }
        if (munmap((void *)s, n) < 0) {
            return 1;
        }
    }
    if (close(fd) < 0) {
        return 1;
    }
    return printf("%zu %zu\n", best, len) < 0 || fflush(stdout) == EOF;
}
