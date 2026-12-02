# 02 · Types, expressions, and conversions

[02_types.c](../examples/02_types.c) compares integer and floating-point division and prints representative type limits. `7 / 2` yields `3`. Converting an operand before dividing makes the floating-point result `3.5`. Casting the integer quotient afterward yields `3.0`. Since C99, integer division truncates toward zero, so `-7 / 2` is `-3` and `-7 % 2` is `-1`. Division by zero and a signed quotient outside its type's range are undefined.

| Type or family | Common role | Portable detail |
| --- | --- | --- |
| `char` | Text bytes and small storage | Plain `char` can be signed or unsigned |
| `int`, `long`, `long long` | Signed arithmetic | Check ranges with `<limits.h>` |
| `size_t` | Sizes and array lengths | Print with `%zu` |
| `double` | Fractional calculations | Decimal fractions can round |
| `bool` from `<stdbool.h>` | Truth values in C17 | Conditions treat zero as false |

Smaller integer operands undergo integer promotion before many operations. Mixed signed/unsigned arithmetic applies conversion rules based on rank and range. For example, `-1 < 1U` is false because the signed value converts to `unsigned int`. Signed overflow is undefined. Unsigned arithmetic wraps modulo one more than the maximum representable value, which still creates bugs when wraparound was unintended. Check a sum before computing it. For two nonnegative `int` values, `a <= INT_MAX - b` proves `a + b` fits.

Precedence groups expressions, while sequencing governs when effects occur. Add parentheses to express intent and keep mutations on separate lines. With `printf`, use a conversion that matches the promoted argument. For example, `%d` takes an `int`, `%ld` takes a `long`, and `%.1f` displays a `double` to one decimal place.

**Try it.** Predict and then print `-9 / 4` and `-9 % 4`. Solve [P02–P03](../practice/questions.md#p02) using integer arithmetic.
