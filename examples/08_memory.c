#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *items;
    size_t length;
    size_t capacity;
} IntVector;

static bool push(IntVector *vector, int value)
{
    if (vector->length == vector->capacity) {
        if (vector->capacity > SIZE_MAX / 2) {
            return false;
        }
        size_t capacity = vector->capacity == 0 ? 4 : vector->capacity * 2;
        if (capacity > SIZE_MAX / sizeof *vector->items) {
            return false;
        }
        int *items = realloc(vector->items, capacity * sizeof *items);
        if (items == NULL) {
            return false;
        }
        vector->items = items;
        vector->capacity = capacity;
    }
    vector->items[vector->length++] = value;
    return true;
}

int main(void)
{
    IntVector vector = {0};
    for (int index = 0; index < 9; ++index) {
        if (!push(&vector, index * index)) {
            fputs("could not grow vector\n", stderr);
            free(vector.items);
            return EXIT_FAILURE;
        }
    }
    printf("length=%zu capacity=%zu last=%d\n",
           vector.length, vector.capacity, vector.items[vector.length - 1]);
    free(vector.items);
    return EXIT_SUCCESS;
}
