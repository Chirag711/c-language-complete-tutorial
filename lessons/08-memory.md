# 08 · Dynamic memory

`malloc` reserves a requested number of bytes and returns a pointer or null. The contents begin uninitialized. `calloc` initializes bytes to zero; all-zero bytes are not a portable initializer for every pointer or floating-point type. `free(NULL)` is allowed. Release each successful allocation once, after its final use.

[08_memory.c](../examples/08_memory.c) appends nine numbers to a vector. It maintains `length <= capacity`. Only indices below length are initialized and readable. Capacity follows `0 → 4 → 8 → 16`. Because each expansion doubles the previous capacity, the total amount copied across a sequence of appends grows linearly. One append can still cost linear time when it triggers expansion.

1. Check whether the capacity must grow.
2. Check both doubling and the multiplication by element size.
3. Call `realloc` with a positive size and save its result in a temporary.
4. On failure, return with the vector untouched. On success, replace the stored pointer and capacity before inserting.

A successful `realloc` ends the old allocation's lifetime even if the returned address looks the same. Borrowed element pointers can become invalid after an append, so store indexes or reacquire pointers after growth. Document ownership explicitly at module boundaries.

**Try it.** Draw the vector before and after the fifth append. Check [P17](../practice/questions.md#p17) for rules on preserving state after a failed allocation.
