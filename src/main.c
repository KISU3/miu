#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PRINT_INTERVAL_NS 100000000L

int main(void)
{
    struct timespec next_print;

    if (clock_gettime(CLOCK_MONOTONIC, &next_print) < 0) {
        perror("clock_gettime");
        return EXIT_FAILURE;
    }

    for (;;) {
        if (puts("miu") == EOF || fflush(stdout) == EOF) {
            perror("stdout");
            return EXIT_FAILURE;
        }

        next_print.tv_nsec += PRINT_INTERVAL_NS;
        if (next_print.tv_nsec >= 1000000000L) {
            next_print.tv_sec += 1;
            next_print.tv_nsec -= 1000000000L;
        }

        int result;
        do {
            result = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME,
                                    &next_print, NULL);
        } while (result == EINTR);

        if (result != 0) {
            errno = result;
            perror("clock_nanosleep");
            return EXIT_FAILURE;
        }
    }
}
