# 05 · Arrays and matrices

An array of `n` elements has valid indexes in `[0, n)`. If the compiler can see the array object, `sizeof array / sizeof array[0]` counts elements. Writing `int values[]` in a parameter declaration adjusts it to `int *values`, so pass the length as a separate argument. A pointer to an element carries no length.

[05_arrays.c](../examples/05_arrays.c) sums rows of an array whose elements are arrays of three integers. In a parameter such as `int matrix[][3]`, the pointer points to a row of three integers. The column count allows the compiler to calculate the row stride. A separately allocated array of row pointers has a different representation. For a dynamically allocated flat matrix use `row * columns + column`, checking the allocation size and index bounds first.

| Matrix row | Values | Sum after each column |
| --- | --- | --- |
| 0 | 1, 2, 3 | 1, 3, 6 |
| 1 | 4, 5, 6 | 4, 9, 15 |

When tracking a minimum or maximum in an arbitrary array, first handle the empty case. For a nonempty array initialize the candidate from its first element. Choosing zero gives the wrong maximum for an all-negative array.

**Try it.** Solve [P10–P12](../practice/questions.md#p10). For rotation, draw the array after each reversal.
