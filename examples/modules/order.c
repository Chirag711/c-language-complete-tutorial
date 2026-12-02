#include "order.h"

#include <stdlib.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void sort_ints(int *values, size_t length)
{
    if (length > 1) {
        qsort(values, length, sizeof *values, compare_ints);
    }
}
