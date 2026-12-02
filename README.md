# C Programming from Basics to Advanced

Start with a single program and work up to writing reusable data structures and a command-line task tracker. The course uses ISO C17 for the runnable code and includes a guide to selected C23 changes.

## Start here

A C compiler and a terminal are enough to run the examples. Install GCC or Clang on Linux, Clang with Xcode Command Line Tools on macOS, or GCC in an MSYS2 UCRT64 terminal on Windows. Check that `gcc --version` or `clang --version` works before continuing.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic examples/01_hello.c -o hello
./hello
```

With GCC available on your PowerShell PATH, use `-o hello.exe` and run `./hello.exe`. Replace `gcc` with `clang` if that is your installed compiler.

For most lessons, substitute the corresponding source file from `examples/` in the compile command. The chapters on [modules](lessons/11-modules.md), [threads](lessons/16-advanced.md#run-two-workers), and the [standard library](lessons/17-standard-library.md) show when you need additional source files or link options.

For each lesson, predict the program's output, compile it, change one input or condition, and trace the result. Try the linked problems before opening the worked answers.

## Course map

| Chapter | Topics |
| --- | --- |
| [01 First program and the build process](lessons/01-build.md) | `main`, headers, compiler versus linker, warnings |
| [02 Types, expressions, and conversions](lessons/02-types.md) | Integer division, promotions, overflow, formatted output |
| [03 Decisions and loops](lessons/03-control.md) | Branches, loop invariants, nested loops, trial division |
| [04 Functions and recursion](lessons/04-functions.md) | Contracts, pass by value, scope, storage duration, Euclid's algorithm |
| [05 Arrays and matrices](lessons/05-arrays.md) | Lengths, bounds, contiguous storage, row-major traversal |
| [06 Strings and input](lessons/06-strings.md) | Null termination, line input, `strtol`, truncation, arguments |
| [07 Pointers and lifetimes](lessons/07-pointers.md) | Addresses, indirection, `const`, aliasing, pointer arithmetic |
| [08 Dynamic memory](lessons/08-memory.md) | Allocation, `realloc`, ownership, growing arrays |
| [09 Structs, enums, and unions](lessons/09-records.md) | Records, tagged unions, alignment, copying |
| [10 Files and error handling](lessons/10-files.md) | Text and binary streams, EOF, cleanup, durable formats |
| [11 Headers and callback interfaces](lessons/11-modules.md) | Linkage, macros, function pointers, `qsort`, separate compilation |
| [12 Bit operations and portability](lessons/12-bits.md) | Masks, shifts, integer widths, byte order, C23 |
| [13 Algorithms and complexity](lessons/13-algorithms.md) | Insertion sort, lower bound, merging, Big-O and invariants |
| [14 Data structures](lessons/14-structures.md) | Linked lists, stacks, queues, hash tables, trees |
| [15 Debugging and testing](lessons/15-debugging.md) | Undefined behavior, sanitizers, debugger, test design |
| [16 Advanced C](lessons/16-advanced.md) | Object representation, `restrict`, atomics, concurrency, generic selection |
| [17 Standard library in practice](lessons/17-standard-library.md) | Text and memory functions, numerical input, math, output buffers, and status codes |

## Practice and projects

- [Logic-building problem set](practice/questions.md) with inputs, boundary cases, and hints.
- [Worked answers](practice/solutions.md) with an invariant or reasoning strategy, complexity, and runnable C implementations.
- [Task tracker capstone](projects/taskcli/README.md) with file persistence, strict argument handling, and edge-case tests.

## Verify the code

The examples require a C compiler. The verification suite also requires Python 3.

```sh
python tools/check.py
python tools/check.py --cc clang
```

The suite builds in a temporary directory, promotes warnings to errors, and checks program outputs, exercise assertions, and capstone behavior. GitHub Actions runs it with GCC and Clang on Linux, including the optional threads example and a Clang sanitizer build.

## References

- [WG14 C standard versions and working drafts](https://www.open-std.org/jtc1/sc22/wg14/www/projects.html)
- [GCC warning options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html)
