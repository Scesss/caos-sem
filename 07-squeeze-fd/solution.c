#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <unistd.h>

int main(void) {
    char buf[4096];
    int space = 0;
    for (;;) {
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n < 0 && errno == EINTR) {
            continue;
        }
        if (n <= 0) {
            return n < 0;
        }

        ssize_t m = 0;
        for (ssize_t i = 0; i < n; ++i) {
            int s = buf[i] == ' ';
            if (!s || !space) {
                buf[m++] = buf[i];
            }
            space = s;
        }

        for (ssize_t i = 0; i < m;) {
            ssize_t k = write(STDOUT_FILENO, buf + i, m - i);
            if (k < 0 && errno == EINTR) {
                continue;
            }
            if (k <= 0) {
                return 1;
            }
            i += k;
        }
    }
}
