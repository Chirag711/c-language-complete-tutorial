# Worked solutions

Each explanation links to its C implementation. The four source files include `main` functions that exercise the implementations with assertions. Run them through `python tools/check.py` from the repository root, or compile one directly with `gcc -std=c17 -Wall -Wextra -Wpedantic practice/solutions/01-foundations.c -o foundations`.

## Foundations

### P01

**First formatted output.** The compiler evaluates `width * height` before the call. The format conversion describes the resulting `int`, and the newline completes the record. The sample gives 28 and uses O(1) time and storage. For variable input, decide how large the product can be before multiplying.

[C implementation](solutions/01-foundations.c#L7) · [Question](questions.md#p01)

### P02

**Split a duration.** For `3661`, divide by `3600` to get one hour, then use `3661 % 3600 = 61`. Dividing that by 60 yields one minute. The final remainder yields one second. Both minutes and seconds lie in `[0, 60)`. The algorithm uses O(1) time and storage.

[C implementation](solutions/01-foundations.c#L13) · [Question](questions.md#p02)

### P03

**Check a signed sum.** If `b > 0`, the forbidden inputs satisfy `a > INT_MAX - b`. If `b < 0`, reject `a < INT_MIN - b`. Each threshold expression is representable in its branch. Only then evaluate the sum. This runs in O(1).

[C implementation](solutions/01-foundations.c#L25) · [Question](questions.md#p03)

### P04

**FizzBuzz classification.** Divisibility is a zero remainder. Checking the intersection first ensures 15 reaches `FizzBuzz`. Checking divisibility by three first would send it down the `Fizz` branch. Classifying one input is O(1).

[C implementation](solutions/01-foundations.c#L35) · [Question](questions.md#p04)

### P05

**Reverse decimal digits.** After each step the accumulator holds the reversal of the processed suffix. Before adding digit `d`, the bound `result <= (UINT_MAX - d) / 10` proves the new value fits. `1200` progresses through `0, 0, 2, 21`. Time is O(number of digits) and extra storage is O(1).

[C implementation](solutions/01-foundations.c#L50) · [Question](questions.md#p05)

### P06

**Build a text triangle.** For row `r`, the inner loop fills indexes `[0, r)`, then writes the terminator at index `r`. Require `r < capacity`. Across height `h`, there are `h * (h + 1) / 2` stars, so the complete display takes O(h²) time and a reusable row takes O(h) space.

[C implementation](solutions/01-foundations.c#L66) · [Question](questions.md#p06)

### P07

**Greatest common divisor.** A divisor common to `a` and `b` also divides `a - k*b`, where `k = a / b`. This preserves common divisors across each reduction. A smaller nonzero operand leads to eventual termination. For positive inputs the step count is O(log min(a,b)); extra storage is O(1).

[C implementation](solutions/01-foundations.c#L79) · [Question](questions.md#p07)

### P08

**Least common multiple with overflow checks.** For positive inputs, `lcm(a,b) = (a / gcd(a,b)) * b`. Divide first to reduce the intermediate. Reject when `a / gcd(a,b) > UINT_MAX / b`. The GCD determines the running time and storage stays constant.

[C implementation](solutions/01-foundations.c#L90) · [Question](questions.md#p08)

### P09

**Recursive digit sum.** If `n < 10`, it is already its own sum. Otherwise, add `n % 10` to the sum of `n / 10`. For `9074`, the calls contribute `4 + 7 + 0 + 9 = 20`. Time and call-stack space are O(number of digits).

[C implementation](solutions/01-foundations.c#L105) · [Question](questions.md#p09)

## Arrays, strings, and pointers

### P10

**Second distinct maximum.** Maintain the largest value in the prefix and the largest value strictly below it. A new largest demotes the old one. Equal maxima leave the second value alone. Explicit presence flags let `INT_MIN` be a valid result. The scan is O(n) with O(1) storage.

[C implementation](solutions/02-arrays-and-text.c#L8) · [Question](questions.md#p10)

### P11

**Rotate left in place.** After reducing `k` to `k % n`, write the array as blocks A and B. Reverse A and B separately, then reverse the result. The final reversal swaps the blocks and restores their internal order. Check for empty input first to avoid division by zero. Time is O(n) and extra storage is O(1).

[C implementation](solutions/02-arrays-and-text.c#L34) · [Question](questions.md#p11)

### P12

**Sum both diagonals.** The diagonals meet where `i == 2 - i`. Skip the second addition at that row. For a generalized square of side n, the scan is O(n) and extra storage is O(1).

[C implementation](solutions/02-arrays-and-text.c#L59) · [Question](questions.md#p12)

### P13

**Palindrome with ignored punctuation.** Advance the left cursor and shrink the right past skipped bytes. If both still delimit a nonempty interval, compare the normalized outer bytes and move inward. The interval is half-open, which keeps empty input safe. Cast through `unsigned char` for character classification. O(n) time, O(1) extra storage.

[C implementation](solutions/02-arrays-and-text.c#L72) · [Question](questions.md#p13)

### P14

**Count whitespace-delimited words.** A Boolean records whether the previous byte belonged to a word. The first nonspace after any whitespace increments the count once. Consecutive nonspace bytes continue the same run. Time is O(n) and extra space O(1).

[C implementation](solutions/02-arrays-and-text.c#L95) · [Question](questions.md#p14)

### P15

**Parse an int safely.** Use `-(INT_MIN + 1)` before adding one in the unsigned type. This computes the magnitude of `INT_MIN` without taking its signed absolute value. Bound each multiply-add before it occurs. Assign `INT_MIN` directly for its full magnitude. O(n) time and O(1) extra space.

[C implementation](solutions/02-arrays-and-text.c#L110) · [Question](questions.md#p15)

### P16

**Return extrema via pointers.** Initialize both candidates from index zero. After each iteration they are the extrema of the processed prefix. Keeping candidates local leaves outputs unchanged on empty input. Time is O(n) and extra storage O(1).

[C implementation](solutions/02-arrays-and-text.c#L137) · [Question](questions.md#p16)

## Memory, files, and algorithms

### P17

**Reserve additional vector capacity.** Use `requested <= SIZE_MAX / sizeof element` to guard the multiplication. Since a real growth request is positive, a null result means failure and the old allocation remains owned by the vector. Resizing can cost O(n) if the allocator moves n values. The test also forces rejection of an impossible size when an `int` occupies more than one byte.

[C implementation](solutions/03-memory-and-algorithms.c#L9) · [Question](questions.md#p17)

### P18

**Evaluate a tagged operation.** A switch handles the operation's tag before reading its payload. Reset sets zero directly. Increment checks the sum and only writes when it is representable. An unrecognized tag returns failure. Time and extra space are O(1).

[C implementation](solutions/03-memory-and-algorithms.c#L33) · [Question](questions.md#p18)

### P19

**Stream a word count.** Each successful read updates the state. After EOF, use `ferror` to distinguish a clean end from a read failure. A guard keeps the counter from wrapping. Assign the caller's result only after a clean end. O(n) time, O(1) extra space.

[C implementation](solutions/03-memory-and-algorithms.c#L62) · [Question](questions.md#p19)

### P20

**Sort records with a callback.** The comparator encodes lexicographic order. If priorities are equal, compare the IDs. The sample sorts to `[(1,9),(2,2),(2,7)]`. Each comparison costs O(1). C does not prescribe `qsort`'s overall complexity or guarantee stable ties.

[C implementation](solutions/03-memory-and-algorithms.c#L85) · [Question](questions.md#p20)

### P21

**Count set bits.** Subtracting one clears the lowest set bit and turns its trailing zeros into ones. AND with the original keeps the higher bits while clearing precisely that set bit. The loop runs once per set bit and uses O(1) extra storage.

[C implementation](solutions/03-memory-and-algorithms.c#L101) · [Question](questions.md#p21)

### P22

**Count occurrences in a sorted array.** The matching elements occupy the interval between the two boundaries. For key 3 the interval is `[1, 4)`. The strict comparison for the upper bound avoids computing `key + 1`, which could overflow. Two binary searches cost O(log n) time and O(1) extra storage.

[C implementation](solutions/03-memory-and-algorithms.c#L112) · [Question](questions.md#p22)

### P23

**Merge sorted arrays.** At each step, the smallest remaining value is one of the two heads. If one range is exhausted, consume the other. Every input element enters the output exactly once. Time is O(n+m) and auxiliary space beyond the output is O(1).

[C implementation](solutions/03-memory-and-algorithms.c#L133) · [Question](questions.md#p23)

### P24

**Maximum contiguous sum.** The best range ending here either starts with this value or extends the best range from the previous position. Compare those two candidates. Start both accumulators with the first value to handle all-negative input. The given bounds fit in `long`. O(n) time and O(1) extra storage.

[C implementation](solutions/03-memory-and-algorithms.c#L150) · [Question](questions.md#p24)

## Data structures

### P25

**Reverse a linked list.** Keep a reversed prefix and the untouched suffix. Save the current next pointer, link the current node to the prefix, then advance both pointers. When the suffix becomes empty, return the prefix head. Time is O(n), extra space O(1).

[C implementation](solutions/04-data-structures.c#L6) · [Question](questions.md#p25)

### P26

**Validate balanced brackets.** The stack contains unmatched openings in arrival order. A closing bracket must match the most recent unmatched opening. Empty stack on a closer, unmatched opening at the end, unsupported characters, and excess depth all fail. O(n) time with a fixed 128-byte stack.

[C implementation](solutions/04-data-structures.c#L24) · [Question](questions.md#p26)

### P27

**Implement a small hash set.** The matching key or first unused slot settles a probe. `1`, `8`, and `15` start at the same slot and land in successive slots. An unused slot proves absence because there is no deletion. A full table terminates after one pass. For a generalized table the worst case is O(capacity).

[C implementation](solutions/04-data-structures.c#L52) · [Question](questions.md#p27)

### P28

**Traverse a search tree.** Insertion follows the ordering invariant until it reaches an empty link. Initialize one pool node before linking it. Traversing left before right yields `1,2,3,5,8`. Insertion costs O(height), and traversal uses O(n) time and O(height) call-stack space.

[C implementation](solutions/04-data-structures.c#L88) · [Question](questions.md#p28)
