# Logic-building questions

For each problem, write down the inputs and outputs, trace a simple case by hand, then decide what must remain true after each step. Run both ordinary and boundary cases. Use the hint only when you need it, then compare your reasoning with the [worked solutions](solutions.md).

## Foundations

### P01

**First formatted output.** Print the area of a 7-by-4 rectangle as `area=28` using named integer dimensions. Change either dimension and predict the line.

<details>
<summary>Hint</summary>

Use a multiplication expression as the value for `%d`.

</details>

### P02

**Split a duration.** Convert a nonnegative count of seconds to hours, remaining minutes, and remaining seconds. Try `0`, `60`, `3599`, and `3661`.

<details>
<summary>Hint</summary>

After dividing by 3600, keep only its remainder for the minute calculation.

</details>

### P03

**Check a signed sum.** Implement `checked_add` for two `int` operands and write the output only on success. Try normal negative input, `INT_MAX + 1`, and `INT_MIN` plus `-1` through the function.

<details>
<summary>Hint</summary>

Check positive and negative second operands separately before evaluating the sum.

</details>

### P04

**FizzBuzz classification.** Return `Fizz`, `Buzz`, `FizzBuzz`, or neither for a positive integer. Try `3`, `5`, `15`, and `16`.

<details>
<summary>Hint</summary>

Handle the intersection before either individual condition.

</details>

### P05

**Reverse decimal digits.** Reverse an unsigned decimal integer. Return failure when the reversed value would exceed `UINT_MAX`. Numeric reversal drops leading zeros from the result. Try `0`, `1200`, and `1032`.

<details>
<summary>Hint</summary>

Peel a digit with `% 10` and test the range before multiplying the accumulator by ten.

</details>

### P06

**Build a text triangle.** For height 4 produce rows `*`, `**`, `***`, `****`. Write a reusable row generator that takes a one-based row number and buffer capacity. Reject zero or insufficient capacity before changing the buffer.

<details>
<summary>Hint</summary>

Use the outer loop for row length and the inner loop for its characters. Reserve a slot for the zero byte.

</details>

### P07

**Greatest common divisor.** Find the GCD of two unsigned values. Define the result for `(0, 0)` as zero. Try `(48, 18)` and `(0, 7)`.

<details>
<summary>Hint</summary>

Replace `(a, b)` with `(b, a % b)` while `b` is nonzero.

</details>

### P08

**Least common multiple with overflow checks.** Return the LCM of unsigned inputs, with zero when either input is zero. Detect overflow. Try `(21, 6)`, `(0, 0)`, and `(UINT_MAX, 2)`.

<details>
<summary>Hint</summary>

Divide one operand by the GCD before multiplying.

</details>

### P09

**Recursive digit sum.** Compute the sum of decimal digits recursively. Try `0`, `7`, and `9074`.

<details>
<summary>Hint</summary>

Use `n / 10` as the smaller subproblem.

</details>

## Arrays, strings, and pointers

### P10

**Second distinct maximum.** Return the second-largest distinct value, or failure if it does not exist. Try `[4,4,1,3]`, `[-8,-3,-5]`, and `[4,4]`.

<details>
<summary>Hint</summary>

Maintain candidates and track whether each candidate exists.

</details>

### P11

**Rotate left in place.** Rotate an array to the left by `k`. Handle empty arrays and `k` beyond the length. Example: `[1,2,3,4,5]` with `k=7` becomes `[3,4,5,1,2]`.

<details>
<summary>Hint</summary>

Treat the array as two blocks and use three reversals.

</details>

### P12

**Sum both diagonals.** For a 3-by-3 matrix of values in `[-1000, 1000]`, sum both diagonals and count the center once. The grid filled from 1 through 9 yields 25.

<details>
<summary>Hint</summary>

For row `i`, the second diagonal is at column `2 - i`.

</details>

### P13

**Palindrome with ignored punctuation.** In the default C locale, compare letters and digits case-insensitively and skip other bytes. Try `A man, a plan, a canal: Panama!`, `ab`, and the empty string.

<details>
<summary>Hint</summary>

Keep two cursors delimiting the remaining interval.

</details>

### P14

**Count whitespace-delimited words.** Count runs of non-whitespace bytes in a C string. Treat spaces, tabs, and newlines according to `isspace`. Try `"  a\tb\n c "`, `""`, and whitespace-only input.

<details>
<summary>Hint</summary>

Count transitions from outside a word to inside one.

</details>

### P15

**Parse an int safely.** Parse `[+-]?[0-9]+` into an `int` with full consumption and a range check. Reject whitespace, an empty sign, out-of-range values, and trailing bytes.

<details>
<summary>Hint</summary>

Accumulate the magnitude in an unsigned type and select a limit based on the sign.

</details>

### P16

**Return extrema via pointers.** Find minimum and maximum from a nonempty array without sorting. Return failure on empty input. Assume distinct writable output objects. Try `[-8, 0, -3]` and a singleton.

<details>
<summary>Hint</summary>

Use local candidates and assign outputs after the scan.

</details>

## Memory, files, and algorithms

### P17

**Reserve additional vector capacity.** Grow a dynamically allocated vector to at least a requested capacity, preserve its values, and leave it unchanged when allocation fails. Requests at or below capacity succeed without allocating.

<details>
<summary>Hint</summary>

Check the byte product and assign the pointer only after successful `realloc`.

</details>

### P18

**Evaluate a tagged operation.** Represent either an integer increment by an arbitrary signed amount or a reset to zero with an enum and union. Return failure if an increment overflows.

<details>
<summary>Hint</summary>

Choose the member based on the tag and reuse the checked-add pattern.

</details>

### P19

**Stream a word count.** Count whitespace-delimited words from a `FILE *` without loading the whole file. Detect read errors. Test an empty stream and `one\n two`.

<details>
<summary>Hint</summary>

Adapt P14's state machine and keep the `fgetc` result in an `int`.

</details>

### P20

**Sort records with a callback.** Use `qsort` to order records by ascending priority, then ascending ID. Try `[(2,7),(1,9),(2,2)]`.

<details>
<summary>Hint</summary>

Compare relationally and use the second field only on a tie.

</details>

### P21

**Count set bits.** Count the ones in an `unsigned` value. Try `0`, `0xB`, and a value with only the highest value bit set.

<details>
<summary>Hint</summary>

Subtract one and compare the bits before and after.

</details>

### P22

**Count occurrences in a sorted array.** Return the number of occurrences of a key by binary search. Try `[1,3,3,3,8]` for `3`, `2`, and `8`.

<details>
<summary>Hint</summary>

Find the first element at least the key and the first element greater than it.

</details>

### P23

**Merge sorted arrays.** Write two sorted arrays into one disjoint output buffer of the combined length. Include empty arrays and duplicates. On equal values, consume the left input first.

<details>
<summary>Hint</summary>

Compare the heads and increment exactly one input cursor after each output.

</details>

### P24

**Maximum contiguous sum.** For a nonempty array of at most 1000 values in `[-1000, 1000]`, return the largest sum of a nonempty contiguous range. Try `[-8,-3,-5]` and `[-2,1,-3,4,-1,2,1,-5,4]`.

<details>
<summary>Hint</summary>

Track the best range ending at the current index and the best seen overall.

</details>

## Data structures

### P25

**Reverse a linked list.** Reverse an acyclic singly linked list by rewiring links. Handle an empty list and one element. Preserve every node.

<details>
<summary>Hint</summary>

Save the remaining-list pointer before changing the current link.

</details>

### P26

**Validate balanced brackets.** Accept strings of `()[]{}` only when their brackets are correctly nested. The exercise supports up to 128 simultaneous openings. Try `([]{})`, `([)]`, `]`, and empty input.

<details>
<summary>Hint</summary>

Push opening brackets and compare each closer with the top.

</details>

### P27

**Implement a small hash set.** Implement membership and insertion of unsigned keys in a seven-slot table with linear probing and no deletion. Insert `1`, `8`, and `15` to force collisions, and test a full table.

<details>
<summary>Hint</summary>

Use an occupied Boolean per slot and stop probing after seven positions.

</details>

### P28

**Traverse a search tree.** Insert distinct integers into a BST backed by a small fixed node pool. Ignore duplicates, detect a full pool, and output an in-order traversal. Try `5,2,8,1,3`.

<details>
<summary>Hint</summary>

Follow a pointer to the child link that may need updating. Traverse left, node, right.

</details>
