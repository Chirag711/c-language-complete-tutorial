# 03 · Decisions and loops

Use `if` and `else` for ranges and compound conditions. Use `switch` for distinct integral cases. A case normally ends with `break` or `return`. The logical operators `&&` and `||` evaluate left to right and short-circuit. In `i < length && values[i] != key`, the second operand runs only when the first is true. Prefer a `for` loop for known progress and `while` for a state-driven loop. A `do` loop always runs its body at least once.

## Prove a trial-division loop

[03_control.c](../examples/03_control.c) classifies `2` through `11`. If `n = a * b` is composite, one factor is at most its square root. At the top of each iteration, every candidate from 2 up to but excluding `divisor` has been ruled out. A zero remainder settles the question immediately. The condition `divisor <= n / divisor` avoids evaluating the potentially overflowing product `divisor * divisor`.

| `n` | Candidate divisors tested | Result |
| --- | --- | --- |
| 2 | none | prime |
| 9 | 2, 3 | composite |
| 11 | 2, 3 | prime |

Trace values at loop entry and after the update. Empty input, one iteration, and the last possible match are good cases for catching off-by-one mistakes. In nested loops, count inner iterations for each outer value. An outer loop of `n` passes with inner lengths `0 ... n-1` still needs quadratic time.

**Try it.** Solve [P04–P06](../practice/questions.md#p04), including the text pattern with two nested loops.
