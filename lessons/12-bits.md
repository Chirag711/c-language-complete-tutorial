# 12 · Bit operations and portability

[12_bits.c](../examples/12_bits.c) uses an unsigned flags field. Create a mask with `1u << position` for a known valid bit position. Set selected bits with OR, clear with AND and a complemented mask, toggle with XOR, and test a mask by comparing the masked expression with zero. Use `(flags & mask) == mask` to require every selected bit.

A shift count must be nonnegative and smaller than the width of the promoted left operand. Signed left shifts can have undefined behavior and the result of right-shifting a negative signed value is implementation-defined in C17. Use unsigned operands for bit manipulation. Watch for integer promotions when using narrow unsigned types. For a portable limit on a shift count, use the number of value bits in the chosen unsigned type.

Here is the state trace for the example, showing the low three bits.

| Step | Bits | Interpretation |
| --- | --- | --- |
| Set read and write | `011` | Both enabled |
| Toggle execute | `111` | All enabled |
| Clear write | `101` | Read and execute enabled |

A C byte has `CHAR_BIT` bits. Many systems have eight-bit bytes, but portable code can check that assumption with `_Static_assert`. Exact-width integer typedefs such as `uint32_t` exist when the implementation provides a matching type. The example encodes a number as two logical octets using shifts and masks. This defines the high-octet-first order independently of the machine's byte order. For protocols or files, decide the exact byte representation before writing values.

## Moving to C23

C23 introduces keywords including `bool`, `true`, `false`, and `nullptr`, plus binary integer literals such as `0b1010`, digit separators such as `1'000`, and the checked integer arithmetic header `<stdckdint.h>`. For example, `ckd_add(&result, a, b)` reports whether a sum fits in the type of `result`. Availability depends on the compiler **and** standard library. The course sources use C17. [WG14 standard versions and drafts](https://www.open-std.org/jtc1/sc22/wg14/www/projects.html)

**Try it.** Implement [P21](../practice/questions.md#p21) and test cases where the highest bit is set.
