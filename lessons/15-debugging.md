# 15 · Debugging and testing

An assertion documents an internal property that should always hold. `assert` can disappear when `NDEBUG` is defined, so keep effects such as opening files and updating state out of production assertions. Validate external inputs with ordinary conditionals and return a useful status. The [debugging example](../examples/15_debugging.c) searches an array and checks empty input, duplicates, and a missing key.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -g -O0 examples/15_debugging.c -o debug-demo
gdb ./debug-demo
```

Inside GDB, use `break first_index`, `run`, `info args`, `next`, `print index`, and `backtrace`. Start from the failing expectation, isolate the smallest input that reproduces it, and inspect where the first incorrect state appears. Stepping backward in your reasoning is often more useful than stepping forward through every line.

On systems with supported sanitizer runtimes, build with `-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer` and run your tests. AddressSanitizer detects many invalid memory accesses on executed paths. UndefinedBehaviorSanitizer catches selected violations such as signed overflow and invalid shift counts. Different inputs and build configurations can exercise different paths.

| Case | Example for a search routine |
| --- | --- |
| Empty | Zero length |
| Single element | One element that matches and one case that misses |
| First/last match | Boundaries where off-by-one mistakes show up |
| Duplicate | Ensure the first index is returned |
| Missing | Confirm the sentinel without reading past the array |

The C standard distinguishes implementation-defined behavior documented by the implementation, unspecified behavior with multiple permitted outcomes, and undefined behavior with no behavior required for that execution. Avoid relying on operand evaluation order when it matters and use checked arithmetic to preserve defined behavior.

**Try it.** Change the search loop bound from `index < length` to `index <= length`, run the example with a sanitizer in a temporary copy, and restore it.
