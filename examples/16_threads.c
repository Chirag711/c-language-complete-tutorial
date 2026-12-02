#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

typedef struct {
    const int *values;
    size_t length;
    int sum;
} Job;

/* The example supplies bounded values whose sum fits in int. */
static int sum_span(void *context)
{
    Job *job = context;
    int sum = 0;
    for (size_t i = 0; i < job->length; ++i) {
        sum += job->values[i];
    }
    job->sum = sum;
    return 0;
}

int main(void)
{
    const int values[] = {1, 2, 3, 4, 5, 6};
    Job jobs[] = {{values, 3, 0}, {values + 3, 3, 0}};
    thrd_t workers[2];
    size_t started = 0;
    for (; started < 2; ++started) {
        if (thrd_create(&workers[started], sum_span, &jobs[started]) != thrd_success) {
            break;
        }
    }
    for (size_t i = 0; i < started; ++i) {
        if (thrd_join(workers[i], NULL) != thrd_success) {
            fputs("could not join worker\n", stderr);
            _Exit(EXIT_FAILURE);
        }
    }
    if (started != 2) {
        fputs("could not start both workers\n", stderr);
        return EXIT_FAILURE;
    }
    printf("threaded sum=%d\n", jobs[0].sum + jobs[1].sum);
    return EXIT_SUCCESS;
}
