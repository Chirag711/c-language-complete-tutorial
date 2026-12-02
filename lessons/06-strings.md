# 06 · Strings and input

A C string is a sequence of characters followed by a zero byte. `char word[] = "cat";` reserves four bytes. String length counts the three characters and array capacity counts all four slots. Use a modifiable array to edit text. Attempting to modify a string literal has undefined behavior. Functions like `strlen` and `strcmp` require valid terminated strings. A length in bytes does not generally count human-readable characters in UTF-8.

[06_strings.c](../examples/06_strings.c) reads one line and accepts a decimal `int`. `fgets` writes at most capacity minus one characters and appends a terminator on success. The newline, when read, remains in the buffer. The program checks for a newline or the end of the stream. If a full buffer is followed by more text, it drains that line and rejects it. This example assumes text without embedded zero bytes. For arbitrary binary input, use an explicit byte count.

`strtol` can return zero for both valid zero and a failed conversion. Set `errno = 0` before calling it. Check whether any characters were consumed, whether the range fits in `long` and `int`, and whether the remainder consists only of permitted whitespace. C classification functions such as `isspace` take `EOF` or a value representable as `unsigned char`.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic examples/06_strings.c -o read-number
echo "  -42  " | ./read-number
```

| Input | Outcome |
| --- | --- |
| `  -42  ` | Accept and print `value=-42` |
| `0` | Accept |
| `12x` | Reject trailing text |
| Blank line | Reject missing number |
| Hundreds of digits | Reject the overlong line |

`int main(int argc, char *argv[])` receives command-line arguments. Validate `argc` before using `argv[1]`. Each supplied argument is already a terminated string. The [capstone](../projects/taskcli/README.md) parses a numeric argument with an explicit decimal grammar.

**Try it.** Complete [P13–P15](../practice/questions.md#p13).
