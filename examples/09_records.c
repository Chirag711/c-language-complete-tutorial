#include <stdio.h>

typedef enum { READING_COUNT, READING_RATIO } ReadingKind;

typedef struct {
    ReadingKind kind;
    union {
        long count;
        double ratio;
    } value;
} Reading;

static void print_reading(Reading reading)
{
    switch (reading.kind) {
    case READING_COUNT:
        printf("count=%ld\n", reading.value.count);
        break;
    case READING_RATIO:
        printf("ratio=%.2f\n", reading.value.ratio);
        break;
    }
}

int main(void)
{
    Reading count = {.kind = READING_COUNT, .value.count = 17};
    Reading ratio = {.kind = READING_RATIO, .value.ratio = 0.75};
    print_reading(count);
    print_reading(ratio);
    return 0;
}
