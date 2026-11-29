# HPS Memory Contract — Phase 1

The Core **never** calls `malloc`, `free`, `realloc`, libc memory functions,
or an operating-system allocator. No allocation or lifetime extension is
performed implicitly. All byte storage belongs to its caller.

## Region API

Public header: `<hps/memory/region.h>`.

- `hps_memory_region` is a non-owning `(unsigned char *, size_t)` pair.
- `hps_memory_region_init` accepts a NULL pointer only for zero bytes.
- `hps_memory_region_slice` validates offsets and lengths using the
  overflow-safe condition `offset <= capacity && length <= capacity-offset`.
- Failure never modifies the output region. Source/output aliasing is valid.
- Empty regions and one-past-the-end zero-length slices are valid. A one-past
  pointer must never be dereferenced.
- A region's data is only valid while the caller's original storage remains
  alive. The caller must also coordinate all concurrent readers/writers.

## Alignment and object lifetime

`hps_memory_region` models **bytes only**. It does not claim that storage
is suitable for objects requiring alignment stricter than `unsigned char`.
Neither `slice` nor `init` aligns pointers. Consumers must not cast `data`
to a more strictly aligned type without an independently proven alignment
and valid object representation/lifetime under the selected language mode.

Portable C90 lacks a general `alignof`, and a portable conversion of an
arbitrary pointer to an integer for alignment checking is not guaranteed.
Therefore no deceptive generic "is aligned" fallback is provided.

## Verification

- Hosted functional test: `hps_memory_region` (including invalid arguments,
  zero-length buffers, boundaries, huge sizes, and aliasing).
- Freestanding compilation: `hps_memory_freestanding` object under
  `-ffreestanding -fno-builtin` for GNU/Clang builds.
- Unresolved symbol gate: `hps_memory_no_external_symbols` must pass;
  the object may not call libc **or any compiler runtime helper**.
- The project matrix starts with GCC/Clang C90, then checks newer standards.

This does not establish WCET, thread safety, memory lifetime correctness in
consumers, MISRA compliance, or final firmware-link independence.
