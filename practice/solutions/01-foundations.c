#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* P01 */
static int rectangle_area(int width, int height)
{
    return width * height; /* Inputs in this exercise are small and positive. */
}

/* P02 */
typedef struct {
    unsigned hours;
    unsigned minutes;
    unsigned seconds;
} Duration;

static Duration split_duration(unsigned seconds)
{
    return (Duration){seconds / 3600u, (seconds % 3600u) / 60u, seconds % 60u};
}

/* P03 */
static bool checked_add(int a, int b, int *sum)
{
    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b)) {
        return false;
    }
    *sum = a + b;
    return true;
}

/* P04 */
static const char *fizzbuzz(unsigned n)
{
    if (n % 15 == 0) {
        return "FizzBuzz";
    }
    if (n % 3 == 0) {
        return "Fizz";
    }
    if (n % 5 == 0) {
        return "Buzz";
    }
    return "";
}

/* P05 */
static bool reverse_decimal(unsigned n, unsigned *reversed)
{
    unsigned value = 0;
    while (n != 0) {
        unsigned digit = n % 10;
        if (value > (UINT_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
        n /= 10;
    }
    *reversed = value;
    return true;
}

/* P06 */
static bool triangle_row(size_t row, char *output, size_t capacity)
{
    if (row == 0 || row >= capacity) {
        return false;
    }
    for (size_t column = 0; column < row; ++column) {
        output[column] = '*';
    }
    output[row] = '\0';
    return true;
}

/* P07 */
static unsigned gcd(unsigned a, unsigned b)
{
    while (b != 0) {
        unsigned remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

/* P08 */
static bool lcm(unsigned a, unsigned b, unsigned *result)
{
    if (a == 0 || b == 0) {
        *result = 0;
        return true;
    }
    unsigned factor = a / gcd(a, b);
    if (factor > UINT_MAX / b) {
        return false;
    }
    *result = factor * b;
    return true;
}

/* P09 */
static unsigned digit_sum(unsigned n)
{
    return n < 10 ? n : n % 10 + digit_sum(n / 10);
}

int main(void)
{
    assert(rectangle_area(7, 4) == 28);
    printf("area=%d\n", rectangle_area(7, 4));
    Duration duration = split_duration(3661);
    assert(duration.hours == 1 && duration.minutes == 1 && duration.seconds == 1);
    duration = split_duration(3599);
    assert(duration.hours == 0 && duration.minutes == 59 && duration.seconds == 59);
    duration = split_duration(0);
    assert(duration.hours == 0 && duration.minutes == 0 && duration.seconds == 0);

    int sum = 99;
    assert(!checked_add(INT_MAX, 1, &sum) && sum == 99);
    assert(!checked_add(INT_MIN, -1, &sum) && sum == 99);
    assert(checked_add(2, -9, &sum) && sum == -7);
    assert(strcmp(fizzbuzz(15), "FizzBuzz") == 0);
    assert(strcmp(fizzbuzz(3), "Fizz") == 0);
    assert(strcmp(fizzbuzz(5), "Buzz") == 0);
    assert(strcmp(fizzbuzz(16), "") == 0);

    unsigned answer;
    assert(reverse_decimal(1200, &answer) && answer == 21);
    assert(reverse_decimal(1032, &answer) && answer == 2301);
    assert(reverse_decimal(0, &answer) && answer == 0);
#if UINT_MAX == 4294967295U
    assert(!reverse_decimal(1234567899U, &answer) && answer == 0);
#endif
    const char *rows[] = {"*", "**", "***", "****"};
    char row[5] = "";
    for (size_t index = 1; index <= 4; ++index) {
        assert(triangle_row(index, row, sizeof row));
        assert(strcmp(row, rows[index - 1]) == 0);
    }
    assert(!triangle_row(0, row, sizeof row));
    assert(!triangle_row(5, row, sizeof row) && strcmp(row, "****") == 0);

    assert(gcd(48, 18) == 6 && gcd(0, 7) == 7 && gcd(0, 0) == 0);
    assert(lcm(21, 6, &answer) && answer == 42);
    assert(lcm(0, 0, &answer) && answer == 0);
    assert(!lcm(UINT_MAX, 2, &answer) && answer == 0);
    assert(digit_sum(0) == 0 && digit_sum(7) == 7 && digit_sum(9074) == 20);
    puts("P01-P09 passed");
    return 0;
}
