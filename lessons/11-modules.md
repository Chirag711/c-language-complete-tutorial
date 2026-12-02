# 11 · Headers and callback interfaces

Each source file plus expanded headers forms a translation unit. Put public declarations and type definitions in a header with an include guard. Define shared functions in one source file and compile the implementation with its own header so the compiler checks consistency. `extern` can declare a shared object, but mutable global state usually makes dependencies and tests harder to manage.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -c examples/modules/order.c -o order.o
gcc -std=c17 -Wall -Wextra -Wpedantic -c examples/modules/main.c -o demo.o
gcc demo.o order.o -o order-demo
./order-demo
```

The [module](../examples/modules/order.c) supplies a comparator to `qsort`. A comparator receives pointers to elements, returns a negative value for less, zero for equal, and a positive value for greater. Use `(a > b) - (a < b)`. Returning `a - b` can overflow. Comparators should define a consistent ordering, and `qsort` does not promise stable ordering for equal keys.

Macros substitute tokens before compilation. A macro such as `#define SQUARE(x) ((x) * (x))` evaluates its argument twice. Passing `i++` causes unsequenced modifications. A small typed `static inline` function evaluates a call argument once. Conditional compilation is useful when adapting an implementation to platform capabilities.

**Try it.** Remove `order.o` from the link command and inspect the diagnostic. Then solve [P20](../practice/questions.md#p20).
