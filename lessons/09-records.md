# 09 · Structs, enums, and unions

Use a struct to group related fields. Write `record.field` for an object and `pointer->field` for a pointer to it. Assigning one structure to another copies field values. An array field is copied as part of that value. A pointer field copies an address and can leave both records referring to the same allocation.

[09_records.c](../examples/09_records.c) represents a reading as either a count or a ratio. An enum names the supported variants. A union overlays their storage, and the adjacent tag tells callers which member holds the meaningful value. Read a member only after checking the tag in this design. Use designated initializers to identify the fields being set.

The compiler may add internal and trailing padding for alignment. `sizeof` reports total object size and `offsetof` reports field offsets. Layout can vary across compilers, targets, and options. Compare meaningful fields for equality. Write files using an explicit encoding and field order so consumers can interpret them independently of in-memory layout.

**Try it.** Add a third variant and all the code that handles it, then complete [P18](../practice/questions.md#p18).
