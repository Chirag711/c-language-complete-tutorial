# 14 · Data structures

Choose a representation based on the operations that need to be fast. Contiguous arrays provide constant-time indexing and good locality. A singly linked list supports constant-time insertion after a known node, but finding the node may take linear time.

[14_structures.c](../examples/14_structures.c) uses a dynamically allocated linked list as a stack and a fixed-size circular array as a queue. In a stack, the most recent pushed item is the first popped. A linked push allocates before updating the head. Pop saves the value and next pointer before freeing the removed node. A queue preserves arrival order. The ring tracks a head index and a length. When the ring is neither empty nor full, the write index is `(head + length) % capacity` in this fixed, small instance. An explicit count distinguishes full from empty.

| Structure | Useful operation | Cost under the stated representation |
| --- | --- | --- |
| Array | Index by position | O(1) |
| Linked stack | Push/pop at head | O(1) |
| Fixed ring queue | Enqueue/dequeue | O(1) |
| Open-addressed hash table | Lookup by key | Expected O(1) with good distribution and bounded load, O(n) worst case |
| Binary search tree | Ordered search | O(height), O(n) worst case if unbalanced |

## Hashing and trees

In an open-addressed table, a key's hash chooses its initial slot. Linear probing checks successive slots until it finds the key or an unused slot. Each probe must have a stopping bound. If deletion is supported, a removed slot needs a tombstone or a repair pass because simply replacing it with an unused slot can hide keys farther along the probe chain. [P27](../practice/questions.md#p27) implements a bounded table.

In a binary search tree, every key in the left subtree is smaller and every key in the right subtree is larger under a no-duplicates policy. In-order traversal visits left, root, right and returns keys in sorted order. Inserting already sorted keys into a plain BST forms a chain. A balanced tree constrains the height to logarithmic growth. [P28](../practice/questions.md#p28) builds a small BST and traverses it.

**Try it.** Solve [P25–P28](../practice/questions.md#p25).
