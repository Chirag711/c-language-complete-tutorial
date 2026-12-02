# 10 · Files and error handling

`fopen` returns a stream or null. `"r"` opens existing text, `"w"` truncates or creates, and `"a"` appends or creates. Add `b` when you need unchanged bytes, especially on Windows. Store a character read by `fgetc` in an `int` so it can represent both every unsigned character and `EOF`. Loop on the read operation. Once it returns `EOF`, use `ferror` to distinguish failure from a normal end.

[10_files.c](../examples/10_files.c) takes a path and streams bytes without loading the whole file. It counts newline bytes, so a final record with no newline contributes bytes but no newline. It closes the stream even after a read failure. On output streams, check the writes and the `fclose` result, since buffered writes can fail late.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic examples/10_files.c -o count-file
./count-file README.md
```

For bulk work, `fread(buffer, 1, capacity, stream)` returns the number of bytes copied. Process exactly that count. Short reads need an EOF/error check. A short `fwrite` needs failure handling. A stable binary format specifies field widths and byte order. A stable text format specifies encoding, separators, escaping, and the rules for malformed records.

For an all-or-nothing rewrite, common production designs create a temporary file, close and check it, then replace the old file with platform-appropriate semantics. ISO C alone does not guarantee a durable, crash-safe replacement. The capstone uses an append-only record format and documents its recovery limits.

**Try it.** Compare a file containing `a\nb` against a file containing `a\nb\n`. Extend the workflow with [P19](../practice/questions.md#p19).
