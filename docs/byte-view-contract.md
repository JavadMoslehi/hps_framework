# HPS ByteView Contract — Read-only and Mutable Views

**Module:** `hps_bytes` (freestanding, no mandatory libc or OS).
**Public interfaces:** `<hps/bytes/view.h>` and
`<hps/bytes/mutable_view.h>`.

## Purpose

`hps_byte_view_t` is a small, borrowed, read-only byte span. It can describe
an ISO 8583 message, TLV payload, network packet or arbitrary byte storage
without ownership, memory allocation, or copying the underlying buffer.
`hps_mutable_byte_view_t` is its writable counterpart for caller-owned
storage, such as a packet being filled by a POS device driver.

```c
typedef struct hps_byte_view_s {
    const unsigned char *data;
    size_t size;
} hps_byte_view_t;

typedef struct hps_mutable_byte_view_s {
    unsigned char *data;
    size_t size;
} hps_mutable_byte_view_t;
```

The `const` protects the data **through this view**. It does not make the
underlying storage immutable or thread-safe; other aliases may modify it.

## Validity and lifetime

- `data == NULL` implies `size == 0`; a zero-length view may also have a
  non-NULL pointer. `NULL` with a nonzero size is invalid.
- The caller guarantees the pointer designates storage with at least `size`
  accessible bytes, that the object lifetime covers every view use, and that
  concurrently accessed storage is correctly synchronized.
- A byte view cannot prove a supplied non-NULL pointer is valid or that its
  length stays within the underlying object. C provides no portable general
  pointer-provenance or object-extent query.
- `hps_byte_view_t` is a copyable **value type**, but copying a view never
  copies or extends ownership of the underlying bytes.
- No alignment beyond access as `unsigned char` is asserted.
- For mutable views the underlying object **must be writable**. Casting away
  `const` from truly constant storage and writing through the result is
  undefined behavior; the API cannot detect this misuse.
- Neither kind of view acquires exclusive ownership or synchronizes access.
  A read-only view can observe later writes performed through a mutable alias.

## Operations

| API | Behavior | Cost |
| --- | --- | --- |
| `hps_byte_view_init` | Validates output and NULL/length; records pointer and length | O(1), no allocation or byte copy |
| `hps_byte_view_subview` | Validates `offset` and `size` before pointer arithmetic; permits `source == out` | O(1), no allocation or byte copy |
| `hps_byte_view_at` | Reads a byte at a validated index into caller output | O(1), copies one byte |
| `hps_mutable_byte_view_init` | Validates output and writable storage address/length | O(1), no allocation or byte copy |
| `hps_mutable_byte_view_subview` | Creates a writable borrowed slice; supports in-place slicing | O(1), no allocation or byte copy |
| `hps_mutable_byte_view_set` | Replaces one in-bounds byte; rejects invalid index | O(1), writes exactly one byte |
| `hps_mutable_byte_view_to_read_only` | Creates a read-only alias of writable storage | O(1), no allocation or byte copy |

Errors use `hps_byte_view_status_t`:

- `HPS_BYTE_VIEW_OK`
- `HPS_BYTE_VIEW_INVALID_ARGUMENT`
- `HPS_BYTE_VIEW_OUT_OF_RANGE`

Each operation leaves its output unchanged on failure. All status values are
explicit. Subview validates `offset <= source->size` and
`size <= source->size - offset` so addition cannot wrap. A zero-length
subview at the end of the region is permitted; never dereference a one-past
pointer. Pointer arithmetic is performed **only** when the pointer is non-NULL.
The mutable API reuses the same status enumeration rather than introducing
another equivalent error domain. Its `set` operation never writes on failure,
and converting to a read-only view never makes other mutable aliases invalid.

## Minimal C90 example

```c
unsigned char packet[8];
hps_mutable_byte_view_t writable;
hps_byte_view_t readable;
hps_byte_view_status_t status;

status = hps_mutable_byte_view_init(&writable, packet, sizeof packet);
if (status == HPS_BYTE_VIEW_OK) {
    status = hps_mutable_byte_view_set(&writable, 0U, 0x5AU);
}
if (status == HPS_BYTE_VIEW_OK) {
    status = hps_mutable_byte_view_to_read_only(&writable, &readable);
}
```

This example intentionally does not initialize unused packet bytes: the
caller must not read them until written. Applications must check individual
operation results according to their own failure policy. The `readable`
view is valid only in the successful branch and while `packet` is alive.

## Dependencies, scope and verification

- `view.h` needs only the Base type/language support; it does not depend on
  `hps_memory_region_t`, the allocator, hosted I/O, heap or any UI system.
- `mutable_view.h` uses the read-only view status and type, but neither
  variant has a dependency on the memory allocator or an external library.
- Public headers and implementations are strict C90-compatible. C++98 and
  newer consumer checks validate C linkage.
- `hps_bytes_freestanding` compiles actual bytes sources with
  `-ffreestanding -fno-builtin` and its undefined symbols are audited.
- Unit tests cover NULL, empty views, end slices, invalid offsets, maximum
  indices, preservation of outputs on errors, and in-place subviews.
- No platform ABI, WCET, MISRA or sector certification is claimed without
  target-specific evidence.

## Future work (not included)

Parsing cursors, endianness decoding, iterators, bulk copy/fill and
serialization must have independently justified contracts and tests.
