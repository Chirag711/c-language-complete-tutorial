#include <stdbool.h>
#include <stdio.h>

static bool is_prime(unsigned n)
{
    if (n < 2) {
        return false;
    }
    for (unsigned divisor = 2; divisor <= n / divisor; ++divisor) {
        if (n % divisor == 0) {
            return false;
        }
    }
    return true;
}

int main(void)
{
    for (unsigned n = 2; n <= 11; ++n) {
        printf("%u %s\n", n, is_prime(n) ? "prime" : "composite");
    }
    return 0;
}
