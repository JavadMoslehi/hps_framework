# Borrowed Buffers, String Views and Shared Operations (BD-001)

**Status:** Adopted for the HPS foundation redesign. API/ABI may change until
the first formally versioned public release.

## Naming and ownership

Use familiar complete English words, not obscure abbreviations. The type name
communicates the domain and whether a descriptor is mutable; the contract
communicates the lifetime and whether an allocation is owned.

| Type | Data contract | Ownership | Package |
| --- | --- | --- | --- |
| `hps_byte_view_t` | `const unsigned char *data`, `size` | borrowed, read-only through this view | Bytes |
| `hps_mutable_byte_view_t` | `unsigned char *data`, `size` | borrowed, writable | Bytes |
| `hps_byte_cursor_t` | borrowed view plus read position | borrowed, read-only source | Bytes |
| `hps_byte_buffer_t` | `unsigned char *data`, `length`, `capacity` | borrowed, writable initialized prefix | Bytes |
| `hps_string_view_t` | `const char *data`, `size` | borrowed; need not end with NUL | String |
| `hps_cstr_buffer_t` | `char *data`, `length`, `capacity` | borrowed; **must** maintain final NUL | Cstr |
| `hps_memory_region_t` | `unsigned char *data`, `size` | borrowed memory region | Memory |

The existing explicit `hps_mutable_byte_view_t` remains canonical: a rename
to `_mut_t`, `_rw_t` or `_wr_t` does not improve the contract and would break
users. `owned` is reserved for a type that actually controls allocation and
release; **none of these descriptors owns storage**. Even a `const` view is not
deeply immutable: another alias may modify underlying storage.

Do not introduce `hps_uint8array_t` as a second name for a raw byte sequence:
`unsigned char` is the standard C object-representation unit, which is not
necessarily an eight-bit octet. The `hps_hex_*` codec explicitly requires
`CHAR_BIT == 8`; it returns an unsupported-width status otherwise.

## Layering and reuse

```text
Memory (copy, fill, compare, move_within)
  |                    |
  v                    v
Bytes (view, cursor, buffer)     String (string_view)
  |                                |
  v                                v
Codec (hex)             Cstr (NUL-terminated buffer)
```

The arrows mean calls/dependencies toward the lower-level library, *not*
inheritance or mandatory dependence between Bytes and String. Specifically,
`hps_byte_buffer_erase` and `hps_cstr_buffer_erase` both call
`hps_memory_move_within`; they do not call each other. A raw array, POS
message and C string can therefore share one proven shifting primitive while
preserving different invariants.

`hps_memory_move_within(storage, capacity, dst, src, count)` intentionally
uses **offsets in one object**. ISO C89 does not provide a portable total order
for pointers to unrelated objects. A general move operation that chooses its
direction using `destination < source` would be undefined for such pointers.
Offsets let HPS handle overlap, full bounds and overflow checks without
pointer-order tricks, heap memory, VLA or compiler extensions.

`hps_memory_copy` deliberately requires non-overlapping source/destination
ranges. The caller must ensure that both ranges are valid for `count` bytes.
Runtime checks cannot generally prove these properties from raw pointers;
do not mistake a `SUCCESS` status for hardware memory-safety enforcement.

## Behavioral contracts

* On argument/capacity/range error, buffer length and destination bytes stay
  unchanged. Hex decoding validates **all** characters before writing output.
* `hps_byte_buffer_clear` drops logical length, but does **not** overwrite the
  backing bytes. Do not use it as a cryptographic zeroization primitive.
* `hps_cstr_buffer_t` always reserves one byte for `\0`, rejects embedded NUL
  on append, and moves the terminator on erase. This is byte-oriented text;
  it does **not** validate Unicode, normalization or locale encodings.
* `hps_string_view_t` can contain `\0`, does not require termination and
  cannot be passed directly to an API expecting a C string.
* `hps_hex_encode` writes uppercase hex **and** `\0`; output capacity must
  be at least `2 * input_length + 1` (checked without multiplication
  overflow). `hps_hex_decode` writes raw octets and accepts upper/lowercase.
  Decode requires even character count; partial decode is rejected.
* Source and destination must not overlap for public append, insert and Hex
  transformations. There is no portable overlap check for arbitrary pointers.
* On successful mutation, borrowed views may observe new contents. Copying
  a buffer descriptor is an alias; it is **not** a deep copy.
* All operations are O(n) worst-case, O(1) extra memory; init, clear and
  append-byte are O(1). No heap, OS or library initialization is required.
  They are reentrant for disjoint storage, but concurrent writes to shared
  underlying storage need external synchronization.

## Legacy mapping without replicating defects

| Old category | HPS API / module | Important change |
| --- | --- | --- |
| `uint8array_delete_from_index_to_length` | `hps_memory_move_within` + `hps_byte_buffer_erase` | Bounded offsets; explicit logical length |
| `string_delete_from_index_to_length` | `hps_cstr_buffer_erase` | Same Memory primitive, preserves final `\0` |
| `memcpy`, `memmove`, `memset` helpers | `hps_memory_copy`, `hps_memory_move_within`, `hps_memory_fill` | No libc symbol, caller-supplied bounds for move |
| `uint8Array_toHexString` | `hps_hex_encode` | No read past input, overflow checked, no silent truncation |
| `string_convertHexStringToUint8Array` | `hps_hex_decode` | Odd/invalid input rejected without partial writes |
| `bytearray_t` using `realloc` | `hps_byte_buffer_t` | Explicit caller-owned backing store; no heap |
| `stringview` | `hps_string_view_t` | Read-only and size-bounded; not necessarily NUL-terminated |

## Package boundaries and future features

* `Memory` supports byte-level algorithms and explicit allocator interfaces.
* `Bytes` supports non-owning views, cursor and resizable-in-place buffers.
* `String` supports non-NUL-terminated character sequences.
* `Cstr` enforces C string termination and will host text-specific operations.
* `Codec` hosts binary/text encodings (currently hexadecimal).
* A typed array/vector needs a separately specified element relocation,
  alignment, lifetime and C++ object-safety contract; it is not correctly
  implemented by blindly treating all non-trivial objects as bytes.
* A `StringBuilder` adds formatting, indentation and output policies, not
  just another alias for `hps_cstr_buffer_t`. Formatting must have a fully
  bounded, freestanding specification before being introduced.
* `Bitwise`/bitsets, Unicode, protocol endianness, and floating-point
  codecs have distinct contracts; they cannot be inferred safely from a
  POS-specific legacy header or assumed to exist because Hex is implemented.

## Verification

Tests: `tests/unit/{memory,bytes,string,cstr,codec}/`,
`tests/property/test_memory_move.c`, `tests/integration/test_shared_ranges.c`,
`tests/interop/test_cpp_buffers.cpp`. Build each with strict C89 first,
then later C dialects and C++98+ consumers. Freestanding object sets are
compiled with `-ffreestanding -fno-builtin -O2` and analyzed as symbol groups:
the checker allows only `hps_*` references defined inside that group, while
rejecting libc/compiler/OS unresolved dependencies. A final toolchain linker
audit is still required before claiming a no-runtime binary.
Production C libraries also compile with `-ffreestanding -fno-builtin` for
GCC/Clang: the audit build must not be the only build disabling libc builtins.
