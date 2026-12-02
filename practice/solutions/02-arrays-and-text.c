#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* P10 */
static bool second_max(const int *values, size_t length, int *answer)
{
    if (length == 0) {
        return false;
    }
    int largest = values[0];
    int second = 0;
    bool have_second = false;
    for (size_t i = 1; i < length; ++i) {
        int value = values[i];
        if (value > largest) {
            second = largest;
            largest = value;
            have_second = true;
        } else if (value < largest && (!have_second || value > second)) {
            second = value;
            have_second = true;
        }
    }
    if (have_second) {
        *answer = second;
    }
    return have_second;
}

/* P11 */
static void reverse(int *values, size_t length)
{
    for (size_t i = 0; i < length / 2; ++i) {
        size_t other = length - 1 - i;
        int saved = values[i];
        values[i] = values[other];
        values[other] = saved;
    }
}

static void rotate_left(int *values, size_t length, size_t steps)
{
    if (length == 0) {
        return;
    }
    steps %= length;
    if (steps == 0) {
        return;
    }
    reverse(values, steps);
    reverse(values + steps, length - steps);
    reverse(values, length);
}

/* P12 */
static int diagonal_sum(const int matrix[3][3])
{
    int sum = 0;
    for (size_t row = 0; row < 3; ++row) {
        sum += matrix[row][row];
        if (row != 2 - row) {
            sum += matrix[row][2 - row];
        }
    }
    return sum;
}

/* P13 */
static bool palindrome(const char *text)
{
    size_t left = 0;
    size_t right = strlen(text);
    while (left < right) {
        unsigned char a = (unsigned char)text[left];
        unsigned char b = (unsigned char)text[right - 1];
        if (!isalnum(a)) {
            ++left;
        } else if (!isalnum(b)) {
            --right;
        } else {
            if (tolower(a) != tolower(b)) {
                return false;
            }
            ++left;
            --right;
        }
    }
    return true;
}

/* P14 */
static size_t word_count(const char *text)
{
    size_t total = 0;
    bool inside = false;
    for (; *text != '\0'; ++text) {
        bool nonspace = !isspace((unsigned char)*text);
        if (nonspace && !inside) {
            ++total;
        }
        inside = nonspace;
    }
    return total;
}

/* P15 */
static bool parse_decimal(const char *text, int *answer)
{
    bool negative = *text == '-';
    if (*text == '+' || negative) {
        ++text;
    }
    if (*text < '0' || *text > '9') {
        return false;
    }
    const unsigned negative_limit = (unsigned)(-(INT_MIN + 1)) + 1u;
    unsigned limit = negative ? negative_limit : (unsigned)INT_MAX;
    unsigned value = 0;
    for (; *text >= '0' && *text <= '9'; ++text) {
        unsigned digit = (unsigned)(*text - '0');
        if (value > (limit - digit) / 10u) {
            return false;
        }
        value = value * 10u + digit;
    }
    if (*text != '\0') {
        return false;
    }
    *answer = negative ? (value == negative_limit ? INT_MIN : -(int)value) : (int)value;
    return true;
}

/* P16 */
static bool extrema(const int *values, size_t length, int *minimum, int *maximum)
{
    if (length == 0) {
        return false;
    }
    int low = values[0];
    int high = values[0];
    for (size_t index = 1; index < length; ++index) {
        if (values[index] < low) {
            low = values[index];
        }
        if (values[index] > high) {
            high = values[index];
        }
    }
    *minimum = low;
    *maximum = high;
    return true;
}

int main(void)
{
    int answer;
    assert(second_max((int[]){4, 4, 1, 3}, 4, &answer) && answer == 3);
    assert(second_max((int[]){-8, -3, -5}, 3, &answer) && answer == -5);
    assert(second_max((int[]){INT_MIN, 0}, 2, &answer) && answer == INT_MIN);
    assert(!second_max((int[]){4, 4}, 2, &answer) && answer == INT_MIN);
    assert(!second_max(NULL, 0, &answer));
    int array[] = {1, 2, 3, 4, 5};
    const int expected[] = {3, 4, 5, 1, 2};
    rotate_left(NULL, 0, 100);
    rotate_left(array, 5, 7);
    rotate_left(array, 5, 5);
    for (size_t i = 0; i < 5; ++i) {
        assert(array[i] == expected[i]);
    }
    const int matrix[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    assert(diagonal_sum(matrix) == 25);
    assert(palindrome("A man, a plan, a canal: Panama!"));
    assert(!palindrome("ab") && palindrome("") && palindrome("..."));
    assert(word_count("  a\tb\n c ") == 3 && word_count("") == 0);
    assert(word_count("   \t\n") == 0);

    char boundary[sizeof(int) * CHAR_BIT + 4];
    snprintf(boundary, sizeof boundary, "%d", INT_MIN);
    assert(parse_decimal(boundary, &answer) && answer == INT_MIN);
    snprintf(boundary, sizeof boundary, "%d", INT_MAX);
    assert(parse_decimal(boundary, &answer) && answer == INT_MAX);
    strcat(boundary, "0");
    assert(!parse_decimal(boundary, &answer) && answer == INT_MAX);
    assert(parse_decimal("+42", &answer) && answer == 42);
    assert(!parse_decimal("-", &answer) && !parse_decimal("12x", &answer));
    assert(!parse_decimal(" 2", &answer) && !parse_decimal("2 ", &answer));

    int low;
    int high;
    assert(extrema((int[]){-8, 0, -3}, 3, &low, &high) && low == -8 && high == 0);
    assert(!extrema(NULL, 0, &low, &high) && low == -8 && high == 0);
    assert(extrema((int[]){5}, 1, &low, &high) && low == 5 && high == 5);
    puts("P10-P16 passed");
    return 0;
}
