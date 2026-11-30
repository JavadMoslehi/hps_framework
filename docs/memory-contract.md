# HPS Memory Contract — Phase 1

The Core **never** calls `malloc`, `free`, `realloc`, libc memory functions,
or an operating-system allocator. No allocation or lifetime extension is
performed implicitly. All byte storage belongs to its caller.

## Region API

Public header: `<hps/memory/region.h>`.

- `hps_memory_region_t` is a non-owning `(unsigned char *, size_t)` pair.
- Strict ISO C90 does not permit aggregate initializers containing addresses
  of automatic storage (e.g. `{ storage, sizeof storage }` for a local array).
  GCC rejects these under `-std=c90 -pedantic-errors`. For a uniform C90–C23
  code path use `hps_memory_region_init(&region, storage, sizeof storage)`.
  C99+ consumers may use aggregate initializers where standard-conforming.
  An unchecked `make()` macro/function is deliberately not provided: it
  cannot enforce the NULL/size invariant and adds another construction API.
- `hps_memory_region_init` accepts a NULL pointer only for zero bytes.
- `hps_memory_region_slice` validates offsets and lengths using the
  overflow-safe condition `offset <= capacity && length <= capacity-offset`.
- Failure never modifies the output region. Source/output aliasing is valid.
- Empty regions and one-past-the-end zero-length slices are valid. A one-past
  pointer must never be dereferenced.
- A region's data is only valid while the caller's original storage remains
  alive. The caller must also coordinate all concurrent readers/writers.

## Alignment and object lifetime

`hps_memory_region_t` models **bytes only**. It does not claim that storage
is suitable for objects requiring alignment stricter than `unsigned char`.
Neither `slice` nor `init` aligns pointers. Consumers must not cast `data`
to a more strictly aligned type without an independently proven alignment
and valid object representation/lifetime under the selected language mode.

Portable C90 lacks a general `alignof`, and a portable conversion of an
arbitrary pointer to an integer for alignment checking is not guaranteed.
Therefore no deceptive generic "is aligned" fallback is provided.

### Portable alignment-offset arithmetic

`<hps/memory/alignment.h>` provides `hps_memory_align_up_offset`.
It rounds **integer byte offsets** up to a positive multiple, returns
`HPS_MEMORY_OUT_OF_RANGE` if the result cannot fit in `size_t`, and leaves
the output unchanged on any failure. Zero alignment is invalid; any
positive multiple is accepted (not only powers of two).

This function does **not** align an arbitrary address. An offset rounded to
8 is suitable for an 8-byte-aligned object only if the base address is
independently known to have the required alignment. Memory allocation,
pointer alignment validation and platform-specific aligned storage remain
separate, future interfaces.

## Verification

- Hosted functional test: `hps_memory_region` (exercises `hps_memory_region_t`,
  including invalid arguments,
  zero-length buffers, boundaries, huge sizes, and aliasing).
- Hosted offset arithmetic test: `hps_memory_alignment` (including exact
  multiples, non-power-of-two factors, zero factor, and size overflow).
- Freestanding compilation: `hps_memory_freestanding` object under
  `-ffreestanding -fno-builtin` for GNU/Clang builds, covering **every**
  Memory Core source file currently registered in that target.
- Unresolved symbol gate: `hps_memory_no_external_symbols` must pass;
  the object may not call libc **or any compiler runtime helper**.
- The project matrix starts with GCC/Clang C90, then checks newer standards.

This does not establish WCET, thread safety, memory lifetime correctness in
consumers, MISRA compliance, or final firmware-link independence.

## Allocator callback interface — phase 1

`<hps/memory/allocator.h>` defines `hps_allocator_t` as a **non-owning** pair
of allocation/deallocation callbacks and a caller-owned context. It is not a
concrete heap implementation, and the Core performs no implicit allocation.

- Requests require `size > 0` and a positive power-of-two alignment.
- An allocator may reject an otherwise valid request with
  `HPS_ALLOC_OUT_OF_MEMORY` or `HPS_ALLOC_UNSUPPORTED_ALIGNMENT`.
- On successful allocation, a provider must return a non-NULL pointer to at
  least `size` writable bytes meeting the requested alignment. Strict C90
  does not provide a portable generic check of the returned address; the
  *provider* is responsible for that guarantee.
- The wrapper preserves the caller's output pointer on failure. A provider
  returning success with NULL is rejected as `HPS_ALLOC_PROVIDER_ERROR`.
- The provider must not create any allocation requiring caller cleanup when
  it reports failure. The wrapper cannot reverse such an implementation bug.
- Deallocation must use the original provider, pointer, size and alignment;
  successful deallocation invalidates all outstanding aliases.
- Only the concrete provider can reliably detect repeated release,
  foreign pointers, or mismatched sizes; the callback ABI itself cannot
  prevent these errors. A failed deallocation does not imply release.
- Context lifetime and concurrency guarantees belong to the caller/provider.
  The API does not promise ISR safety, bounded execution time or thread
  safety. Providers used in safety-critical systems need separate evidence.

The test provider uses a fixed caller-owned byte array (alignment 1 only),
verifies exhaustion and repeated release, and makes no libc calls. This
does **not** constitute a general-purpose pool or arena allocator.
