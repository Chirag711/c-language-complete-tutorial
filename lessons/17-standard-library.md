# 17 · Standard library in practice

Choose library functions by contract. Take note of which parameters require a terminated string, which take a byte count, how errors are reported, and who owns any returned pointer.

| Header | Operations to learn | What to check |
| --- | --- | --- |
| `<string.h>` | `strlen`, `strcmp`, `memchr`, `memcpy`, `memmove` | Buffer bounds, termination, and overlap |
| `<stdlib.h>` | `strtol`, `strtod`, `malloc`, `qsort`, `bsearch` | Range, trailing input, allocation failure, sorted order |
| `<stdio.h>` | `fgets`, `snprintf`, `fread`, `fwrite`, `fclose` | Counts, truncation, EOF, and close failures |
| `<math.h>` | `isfinite`, `fabs`, `sqrt`, `hypot` | Domains, special values, and link options |
| `<ctype.h>` | `isspace`, `isdigit`, `tolower` | Use `EOF` or an `unsigned char` value |
| `<stddef.h>` and `<stdint.h>` | `size_t`, `ptrdiff_t`, `offsetof`, fixed-width integer types | Representable ranges and available widths |

For a formatted string, `snprintf` returns the number of characters it would have written, excluding the terminator, or a negative value on an encoding error. Once you have checked for a negative result, a return value greater than or equal to capacity means truncation. Reserve space for the terminator when computing required capacity. To copy binary data where regions overlap, use `memmove`, whose semantics preserve the original source bytes for the copy.

## Parse and compute with floating-point input

[17_library.c](../examples/17_library.c) accepts two coordinates and prints their distance from the origin. `strtod` accepts floating-point syntax in the active locale. This program starts in the default C locale, accepts leading whitespace through `strtod`, and requires full consumption through the end pointer. It rejects range errors and non-finite results such as infinity and NaN.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic examples/17_library.c -o distance -lm
./distance 3 4
```

The program prints `distance=5.000`. `hypot(x, y)` avoids undue intermediate overflow and underflow from directly computing `sqrt(x*x + y*y)`. The final result may still exceed the range of `double`. The example rejects a non-finite distance and checks whether the formatted display fits. On systems with a separate math library, link with `-lm` after the source or object files that need it.

**Try it.** Test `0 0`, `-3 4`, `NaN 2`, and `3x 4`. Then change the formatting to `%.3g` and compare how large and small values display. Keep the output bound check.
