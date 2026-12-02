#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t first_index(const int *values, size_t length, int key)
{
    for (size_t index = 0; index < length; ++index) {
        if (values[index] == key) {
            return index;
        }
    }
    return length;
}

int main(void)
{
    int values[] = {-5, 8, 8, 12};
    assert(first_index(NULL, 0, 8) == 0);
    assert(first_index(values, 1, -5) == 0);
    assert(first_index(values, 1, 8) == 1);
    assert(first_index(values, 4, 8) == 1);
    assert(first_index(values, 4, 12) == 3);
    assert(first_index(values, 4, 99) == 4);
    puts("search checks passed");
    return 0;
}
