#include "order.h"

#include <stdio.h>

int main(void)
{
    int values[] = {3, -1, 0, 3};
    size_t length = sizeof values / sizeof values[0];
    sort_ints(values, length);
    for (size_t i = 0; i < length; ++i) {
        printf("%d%s", values[i], i + 1 == length ? "\n" : " ");
    }
    return 0;
}
