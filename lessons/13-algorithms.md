# 13 · Algorithms and complexity

Measure growth in the input size. A maximum scan uses linear time and constant extra space. Binary search on a sorted array removes roughly half the candidates per step and needs logarithmic time. Insertion sort can take quadratic time with reverse-sorted input and linear time with already sorted input. Big-O describes an upper bound on growth, which can be specified for a worst, average, or best case.

[13_algorithms.c](../examples/13_algorithms.c) builds a sorted prefix one insertion at a time. Before iteration `i`, the first `i` values are sorted and contain exactly their original elements. Saving the next value before shifting frees a slot. Shifting only elements strictly greater preserves the relative order of equal keys. The algorithm uses constant extra space.

Lower bound returns the first index with value greater than or equal to a key, or the length if every value is smaller. It finds the insertion point even when the key is absent. All indexes below `low` are known smaller, and all indexes at or above `high` are known greater than or equal. Where possible answers are adjacent, the half-open interval prevents unsigned underflow.

| Step for key 3 in `[1, 3, 3, 6, 8]` | `[low, high)` | Midpoint value | Decision |
| --- | --- | --- | --- |
| 1 | `[0, 5)` | 3 | Set high to 2 |
| 2 | `[0, 2)` | 3 | Set high to 1 |
| 3 | `[0, 1)` | 1 | Set low to 1 |

To merge two sorted arrays, compare their unconsumed heads and take the smaller. The output prefix remains sorted, and each iteration consumes exactly one element. This is the building block of merge sort, which combines a divide-and-conquer recurrence with linear total merge work per level. A typical array implementation takes O(n log n) time and O(n) auxiliary storage.

**Try it.** Solve [P22–P24](../practice/questions.md#p22).
