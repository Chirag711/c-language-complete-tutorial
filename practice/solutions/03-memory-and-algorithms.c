#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* P17 */
typedef struct {
    int *values;
    size_t length;
    size_t capacity;
} Vector;

static bool reserve(Vector *vector, size_t wanted)
{
    if (wanted <= vector->capacity) {
        return true;
    }
    if (wanted > SIZE_MAX / sizeof *vector->values) {
        return false;
    }
    int *values = realloc(vector->values, wanted * sizeof *values);
    if (values == NULL) {
        return false;
    }
    vector->values = values;
    vector->capacity = wanted;
    return true;
}

/* P18 */
typedef enum { INCREMENT, RESET } OperationKind;

typedef struct {
    OperationKind kind;
    union {
        int amount;
    } payload;
} Operation;

static bool apply_operation(Operation operation, int *value)
{
    switch (operation.kind) {
    case INCREMENT: {
        int amount = operation.payload.amount;
        if ((amount > 0 && *value > INT_MAX - amount)
            || (amount < 0 && *value < INT_MIN - amount)) {
            return false;
        }
        *value += amount;
        return true;
    }
    case RESET:
        *value = 0;
        return true;
    }
    return false;
}

/* P19 */
static bool count_stream_words(FILE *stream, size_t *result)
{
    size_t count = 0;
    bool inside = false;
    int character;
    while ((character = fgetc(stream)) != EOF) {
        bool nonspace = !isspace(character);
        if (nonspace && !inside) {
            if (count == SIZE_MAX) {
                return false;
            }
            ++count;
        }
        inside = nonspace;
    }
    if (ferror(stream)) {
        return false;
    }
    *result = count;
    return true;
}

/* P20 */
typedef struct {
    int priority;
    int id;
} Record;

static int compare_records(const void *left, const void *right)
{
    const Record *a = left;
    const Record *b = right;
    if (a->priority != b->priority) {
        return (a->priority > b->priority) - (a->priority < b->priority);
    }
    return (a->id > b->id) - (a->id < b->id);
}

/* P21 */
static unsigned popcount(unsigned value)
{
    unsigned count = 0;
    while (value != 0) {
        value &= value - 1u;
        ++count;
    }
    return count;
}

/* P22 */
static size_t boundary(const int *values, size_t length, int key, bool upper)
{
    size_t low = 0;
    size_t high = length;
    while (low < high) {
        size_t middle = low + (high - low) / 2;
        if (values[middle] < key || (upper && values[middle] == key)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}

static size_t occurrences(const int *values, size_t length, int key)
{
    return boundary(values, length, key, true) - boundary(values, length, key, false);
}

/* P23 */
static void merge(const int *left, size_t left_len, const int *right,
                  size_t right_len, int *output)
{
    size_t i = 0;
    size_t j = 0;
    while (i < left_len && j < right_len) {
        *output++ = left[i] <= right[j] ? left[i++] : right[j++];
    }
    while (i < left_len) {
        *output++ = left[i++];
    }
    while (j < right_len) {
        *output++ = right[j++];
    }
}

/* P24 */
static long max_contiguous_sum(const int *values, size_t length)
{
    long ending_here = values[0];
    long best = ending_here;
    for (size_t index = 1; index < length; ++index) {
        long value = values[index];
        long extended = ending_here + value;
        ending_here = extended > value ? extended : value;
        if (ending_here > best) {
            best = ending_here;
        }
    }
    return best;
}

int main(void)
{
    Vector vector = {0};
    assert(reserve(&vector, 0) && vector.values == NULL);
    assert(reserve(&vector, 1));
    vector.values[0] = 42;
    vector.length = 1;
    assert(reserve(&vector, 8));
    assert(vector.length == 1 && vector.values[0] == 42);
    if (sizeof *vector.values > 1) {
        int *saved = vector.values;
        assert(!reserve(&vector, SIZE_MAX));
        assert(vector.values == saved && vector.capacity == 8 && saved[0] == 42);
    }
    free(vector.values);

    int value = INT_MAX;
    Operation increment = {.kind = INCREMENT, .payload.amount = 1};
    assert(!apply_operation(increment, &value) && value == INT_MAX);
    assert(apply_operation((Operation){.kind = RESET}, &value) && value == 0);
    assert(apply_operation(increment, &value) && value == 1);

    FILE *stream = tmpfile();
    assert(stream != NULL);
    size_t count;
    assert(count_stream_words(stream, &count) && count == 0);
    assert(fseek(stream, 0, SEEK_SET) == 0);
    assert(fputs("one\n two", stream) >= 0);
    assert(fseek(stream, 0, SEEK_SET) == 0);
    assert(count_stream_words(stream, &count) && count == 2);
    assert(fclose(stream) == 0);

    Record records[] = {{2, 7}, {1, 9}, {2, 2}};
    qsort(records, sizeof records / sizeof records[0], sizeof records[0], compare_records);
    assert(records[0].id == 9 && records[1].id == 2 && records[2].id == 7);
    assert(popcount(0) == 0 && popcount(0xBu) == 3);
    assert(popcount(UINT_MAX ^ (UINT_MAX >> 1)) == 1);

    const int values[] = {1, 3, 3, 3, 8};
    assert(occurrences(NULL, 0, 3) == 0);
    assert(occurrences(values, 5, 3) == 3);
    assert(occurrences(values, 5, 2) == 0 && occurrences(values, 5, 8) == 1);
    assert(occurrences((int[]){INT_MAX, INT_MAX}, 2, INT_MAX) == 2);

    int output[5];
    const int sorted[] = {1, 2, 3, 3, 8};
    merge((int[]){1, 3, 8}, 3, (int[]){2, 3}, 2, output);
    for (size_t i = 0; i < 5; ++i) {
        assert(output[i] == sorted[i]);
    }
    merge(NULL, 0, values, 5, output);
    assert(output[0] == 1 && output[4] == 8);
    merge(NULL, 0, NULL, 0, NULL);
    assert(max_contiguous_sum((int[]){-8, -3, -5}, 3) == -3);
    assert(max_contiguous_sum((int[]){-2, 1, -3, 4, -1, 2, 1, -5, 4}, 9) == 6);

    puts("P17-P24 passed");
    return 0;
}
