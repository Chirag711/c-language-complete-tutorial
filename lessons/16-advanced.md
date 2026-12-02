# 16 · Advanced C

## Object representation and aliasing

Every object has a representation that can be inspected as bytes using an `unsigned char` pointer. Alignment applies to typed accesses. Guessing that a byte buffer can be safely loaded through a cast to a wider typed pointer can fail due to alignment, effective type, or byte-order assumptions. Use `memcpy` for representations of compatible objects. Use explicit decoding for external bytes. Comparing a whole struct via `memcmp` can compare padding, so use field-wise comparisons for semantic equality. Use `memmove` when copying between overlapping regions.

The [advanced program](../examples/16_advanced.c) copies an integer representation into bytes and back to the same integer type. It also shows `restrict` and `_Generic`. A `restrict`-qualified parameter can express an aliasing contract. For this example's transform, the written destination array must be disjoint from the source array. Violating the function's aliasing promise can make behavior undefined. `_Generic` selects an expression based on the controlling expression's type at compile time and does not evaluate that controlling expression.

## Threads and atomics

In C's memory model, a data race between threads requires conflicting accesses to the same location, at least one of which is non-atomic, with neither access ordered before the other. A data race is undefined behavior. Use a mutex for related mutable state whose invariants must hold together. An atomic operation provides atomicity for an individual atomic object. The standard permits implementations without atomics or the standard threads library.

An atomic fetch-add with `memory_order_relaxed` can count events when only the counter itself is shared. Relaxed ordering cannot publish unrelated data. When a consumer's acquire load observes a producer's release store to the same atomic flag, prior producer writes happen before following consumer reads, subject to the ownership and lifetime rules for the data. Sequential consistency is a reasonable starting point for simple atomic programs. Using `volatile` alone does not provide inter-thread synchronization.

### Run two workers

[16_threads.c](../examples/16_threads.c) gives each worker a disjoint span of an immutable array and a private `sum` field. `thrd_create` starts each worker with a pointer to its job. The main thread leaves the input and jobs alive and waits for every started worker using `thrd_join`. A successful join synchronizes with the worker's termination, allowing the main thread to read that worker's sum. No atomic counter is needed because workers share no writable object.

On Linux with a C library that provides `<threads.h>`, compile the example with:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -pthread examples/16_threads.c -o threads-demo
./threads-demo
```

The output is `threaded sum=21`. If the second thread cannot start, the program joins the first before exiting. If a join fails, the program terminates without using a possibly incomplete result. To check this optional example with the rest of the course, pass `--threads` to the verification script.

## Design with explicit contracts

For a parser, describe the grammar, maximum input length, treatment of whitespace, and failure behavior. For an allocation API, say who frees each result and when borrows expire. For a parallel operation, specify which objects each thread owns and how the threads coordinate. Advanced correctness follows from these local rules plus tests at their boundaries.

**Try it.** Explain why overlapping buffers break the example's `restrict` contract, then work through the [capstone](../projects/taskcli/README.md).
