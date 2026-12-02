#include <stdio.h>

static unsigned gcd_iterative(unsigned a, unsigned b)
{
    while (b != 0) {
        unsigned remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

static unsigned gcd_recursive(unsigned a, unsigned b)
{
    return b == 0 ? a : gcd_recursive(b, a % b);
}

int main(void)
{
    printf("iterative=%u recursive=%u\n",
           gcd_iterative(48, 18), gcd_recursive(48, 18));
    return 0;
}
