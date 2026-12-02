# 01 · First program and the build process

Compile and run [01_hello.c](../examples/01_hello.c) using the command in the [README](../README.md). The output is `Hello, C!` followed by a newline.

`#include <stdio.h>` exposes the declaration of `puts`. The compiler uses that declaration to check the call. Execution starts in `main` in a hosted program. The `void` parameter list says the function takes zero arguments. `puts` writes a string and appends a newline. The process uses the return value of `main` as its exit status. Zero means success.

## Follow the build

| Stage | What it does | Inspect it |
| --- | --- | --- |
| Preprocessing | Expands includes and macros | `gcc -E examples/01_hello.c` |
| Compilation | Checks the translation unit and emits assembly | `gcc -std=c17 -S examples/01_hello.c -o hello.s` |
| Assembly | Produces object code and relocation information | `gcc -std=c17 -c examples/01_hello.c -o hello.o` |
| Linking | Resolves external references and produces an executable | `gcc hello.o -o hello` |

A missing semicolon typically produces a compiler diagnostic. A declaration with no definition can pass compilation and then fail at link time with an undefined reference. A program can also build cleanly and still return the wrong answer. Build with warnings, then run cases whose answers you already know.

**Try it.** Add a second call that prints your name. Intentionally remove a semicolon, read the first diagnostic, then restore it. Work through [P01](../practice/questions.md#p01).
