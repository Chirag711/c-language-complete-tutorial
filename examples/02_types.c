#include <limits.h>
#include <stdio.h>

int main(void)
{
    const int total = 7;
    const int people = 2;
    printf("quotient=%d remainder=%d average=%.1f\n",
           total / people, total % people, (double)total / people);
    printf("integer division: %d remainder %d\n", -total / people, -total % people);
    printf("int occupies %zu bytes; maximum=%d\n", sizeof total, INT_MAX);
    return 0;
}
