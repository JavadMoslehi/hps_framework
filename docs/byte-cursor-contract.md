# HPS Byte Cursor — Read-only Sequential Parsing

**Module:** `hps_bytes` (freestanding). **Public API:**
`<hps/bytes/cursor.h>`.

## Intended use

A `hps_byte_cursor_t` walks a borrowed byte sequence in order. It is useful
for processing POS frames, TLV fields, network headers and bounded binary
protocols. It does not own the data, allocate memory, copy the source bytes,
perform I/O, or impose a protocol or byte order.

```c
typedef struct hps_byte_cursor_s {
    hps_byte_view_t source;
    size_t position;
} hps_byte_cursor_t;
```

The source view is copied by value; the backing bytes are **not copied**.
The source storage must remain accessible during every cursor operation and
during the lifetime of any view returned by `read_view`.

## Invariants and failure semantics

- `source.data == NULL` is valid only when `source.size == 0`.
- `position <= source.size` must hold. A caller that modifies public fields
  directly is responsible for preserving all invariants.
- A valid cursor never performs pointer subtraction, pointer arithmetic on
  NULL, or an addition that may overflow `size_t`.
- Before advancing, each operation verifies the requested count against
  `source.size - position`.
- **Transactional failures:** all operations preserve cursor position on
  failure; output parameters remain unchanged on failure as long as the
  documented non-aliasing contract is respected.
- `read_view` rejects `out == &cursor->source`; `remaining` rejects output
  pointers to the cursor's own `position` or `source.size` fields. Other
  output pointers must not overlap cursor metadata.
- Input pointers and their true underlying object extents cannot be proved
  by portable C at runtime. Passing forged, dangling, or undersized buffers
  violates the caller's contract even when the stored size looks plausible.

## Status codes

| Code | Meaning |
| --- | --- |
| `HPS_BYTE_CURSOR_OK` | Operation completed |
| `HPS_BYTE_CURSOR_INVALID_ARGUMENT` | NULL argument, corrupted cursor invariant, or forbidden metadata alias |
| `HPS_BYTE_CURSOR_INSUFFICIENT_DATA` | Requested bytes exceed the remaining input |

The statuses are deliberately separate from `hps_byte_view_status_t`:
truncated protocol input is distinct from malformed cursor arguments.

## API and worst-case resource use

| Operation | Behavior | Time / additional memory |
| --- | --- | --- |
| `hps_byte_cursor_init` | Validates and records a borrowed source; position = 0 | O(1) / O(1) |
| `hps_byte_cursor_remaining` | Returns unread byte count | O(1) / O(1) |
| `hps_byte_cursor_read_u8` | Reads one byte and advances by one | O(1) / O(1) |
| `hps_byte_cursor_read_view` | Borrows next `count` bytes and advances | O(1) / O(1) |
| `hps_byte_cursor_skip` | Advances by `count` without reading | O(1) / O(1) |

Zero-count reads and skips are valid at the end, returning an empty view when
appropriate. A non-NULL empty view at the end can hold a one-past pointer;
it must never be dereferenced.

## Example: read a POS header byte and payload

```c
unsigned char packet[3] = { 0x01U, 0xAAU, 0xBBU };
hps_byte_view_t source;
hps_byte_view_t payload;
hps_byte_cursor_t cursor;
unsigned char tag;

if (hps_byte_view_init(&source, packet, sizeof packet) == HPS_BYTE_VIEW_OK &&
    hps_byte_cursor_init(&cursor, &source) == HPS_BYTE_CURSOR_OK &&
    hps_byte_cursor_read_u8(&cursor, &tag) == HPS_BYTE_CURSOR_OK &&
    hps_byte_cursor_read_view(&cursor, 2U, &payload) == HPS_BYTE_CURSOR_OK) {
    /* tag == 0x01U, payload.data points at &packet[1]. */
}
```

The API provides **framing mechanics**, not TLV validation, transaction
authentication, message-size enforcement or protocol conformance.

## Concurrency, targets and verification

- The cursor contains mutable position state. Sharing one instance across
  threads/interrupt contexts without external synchronization is unsafe.
  Separate cursor instances may traverse the same read-only buffer if its
  lifetime and concurrent modification are controlled.
- No claims of ISR-safety or deterministic WCET on all targets are made;
  there are no blocking calls, loops, allocation or recursion in the API.
- Verify with `hps_byte_cursor`, `hps_cpp_byte_cursor`, and the Bytes Core
  freestanding undefined-symbol audit. The local GCC checks do not replace
  a full Clang/CMake matrix, static-analysis review or embedded target link.

## Intentionally out of scope

Write cursors, multi-byte endian decoding, checkpoint/rollback parsing,
signed/unsigned integer decoders, and protocol-specific error handling
require separate contracts and tests before implementation.
