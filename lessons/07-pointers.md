# 07 · Pointers and lifetimes

`&value` yields the address of an object. Given a valid pointer `p` to that object, `*p` designates it. [07_pointers.c](../examples/07_pointers.c) shows two independent pointer variables that refer to the same integer. After one writes through its pointer, the other reads the updated value. The swap function copies both pointer arguments and modifies their pointees. Swapping an object with itself is well-defined for this implementation.

| Declaration | What can change through this name |
| --- | --- |
| `int *p` | Pointer and pointee |
| `const int *p` | Pointer |
| `int *const p = &value` | Pointee |
| `const int *const p = &value` | Neither |

Adding one to an element pointer advances by one element. You may form a pointer just past an array to mark the end. Dereferencing the end pointer is undefined. Subtract pointers only within the same array or at its one-past position, and only when the result fits in `ptrdiff_t`.

## Track validity

At each dereference ask which object is targeted, whether it is still alive, and whether the access is within bounds and allowed by its type. A null pointer is a sentinel. An uninitialized pointer has an indeterminate value. A pointer to an expired local or released allocation has lost its target. Setting the pointer that you freed to null does not repair any aliases.

**Try it.** Draw the pointer arrows before and after `swap`, then solve [P16](../practice/questions.md#p16).
