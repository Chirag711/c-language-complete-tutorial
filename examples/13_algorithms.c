#include <stddef.h>
#include <stdio.h>

static void insertion_sort(int *values, size_t length)
{
    for (size_t index = 1; index < length; ++index) {
        int key = values[index];
        size_t hole = index;
        while (hole > 0 && values[hole - 1] > key) {
            values[hole] = values[hole - 1];
            --hole;
        }
        values[hole] = key;
    }
}

static size_t lower_bound(const int *values, size_t length, int key)
{
    size_t low = 0;
    size_t high = length;
    while (low < high) {
        size_t middle = low + (high - low) / 2;
        if (values[middle] < key) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}

int main(void)
{
    int values[] = {8, 3, 1, 6, 3};
    size_t length = sizeof values / sizeof values[0];
    insertion_sort(values, length);
    for (size_t i = 0; i < length; ++i) {
        printf("%d%s", values[i], i + 1 == length ? "\n" : " ");
    }
    printf("lower_bound(3)=%zu lower_bound(9)=%zu\n",
           lower_bound(values, length, 3), lower_bound(values, length, 9));
    return 0;
}
