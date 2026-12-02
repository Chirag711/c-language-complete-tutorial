#include <stddef.h>
#include <stdio.h>
#include <string.h>

#ifndef __STDC_NO_ATOMICS__
#include <stdatomic.h>
#endif

#define KIND_OF(value) _Generic((value), int: "int", double: "double", default: "other")

/* The source and destination ranges must be disjoint. */
static void double_values(size_t length, double *restrict destination,
                          const double *restrict source)
{
    for (size_t i = 0; i < length; ++i) {
        destination[i] = source[i] * 2.0;
    }
}

int main(void)
{
    unsigned number = 1234;
    unsigned char bytes[sizeof number];
    unsigned restored;
    memcpy(bytes, &number, sizeof bytes);
    memcpy(&restored, bytes, sizeof restored);

    double input[] = {2.0, 4.0};
    double output[2];
    double_values(2, output, input);
    printf("restored=%u output=%.1f %.1f type=%s\n",
           restored, output[0], output[1], KIND_OF(output[0]));

#ifndef __STDC_NO_ATOMICS__
    atomic_uint events;
    atomic_init(&events, 0u);
    atomic_fetch_add_explicit(&events, 1u, memory_order_relaxed);
    printf("events=%u\n", atomic_load_explicit(&events, memory_order_relaxed));
#endif
    return 0;
}
