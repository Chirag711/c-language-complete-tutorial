# 04 · Functions and recursion

A function contract describes inputs, outputs, edge cases, and side effects. C passes arguments by value. Reassigning a parameter changes a local copy. Passing an address still copies the pointer value, but dereferencing that copy can change the caller's object.

[04_functions.c](../examples/04_functions.c) implements Euclid's algorithm twice. If `b` is nonzero, the common divisors of `a` and `b` are exactly the common divisors of `b` and `a % b`. For `48, 18`, the pairs become `18, 12`, `12, 6`, then `6, 0`. The remainder is always less than `b`, so the algorithm terminates. The implementation defines `gcd(0, 0)` to return zero. The iterative version uses constant extra space. The recursive version consumes a call frame per step unless a compiler optimization eliminates it.

## Scope, lifetime, and declarations

- Block scope controls where a name is visible. The lifetime of an ordinary local ends when execution leaves its block.
- A block-local `static` has a name visible only in its block and an object that persists for the program's duration.
- A file-scope function declared `static` has internal linkage. Its name is private to that translation unit.
- Declare a function before calling it. Put declarations that other source files need in a header and keep internal helpers in the implementation.

**Try it.** Avoid recursion with depth proportional to a user-supplied integer unless you can bound the depth. Practice [P07–P09](../practice/questions.md#p07).
