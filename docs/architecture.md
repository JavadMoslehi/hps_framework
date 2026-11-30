# Architecture and Dependency Boundaries

```text
Applications / target integration
    |
Optional hosted adapters (OS, filesystem, threads, I/O, allocator)
    |
Freestanding-capable libraries (memory, bytes, strings, algorithms)
    |
Core (language, types, contracts, arithmetic, compiler capabilities)
```

Dependencies travel **downward only**. Hosted adapters must never be a
transitive requirement of the core. A module may have both a freestanding
implementation and separately named hosted conveniences.

For the concrete Memory / Bytes / String / Cstr / Codec dependency graph,
borrowed ownership contracts and common range operations, see
[buffers-and-shared-operations.md](buffers-and-shared-operations.md).

## First integration target: POS

The first intended real application is a Linux/Windows terminal prototype
followed by resource-constrained payment terminals. An optional retained-mode
UI module may provide widget trees, explicit focus/events, layout and a
backend-independent painter. All platform display, keyboard and terminal
operations belong in injected adapters, not Base, Memory or Bytes.
No general-purpose UI runtime or implicit heap is required by the Core.
The C89-compatible explicit Widget API stays authoritative; declarative
builders are optional syntax layered over validated caller-owned objects.

## Public interfaces

- Public headers live under `include/hps/` and compile independently.
- Implementation-only details use `detail/` or `src/` and are not stable API.
- C-callable functions use the project's C++ linkage macros.
- All externally visible names use documented `hps_` / `HPS_` prefixes.
- New public identifiers follow [NC-001](naming-conventions.md); changes to
  established public names require documented source/ABI impact review.
- API/ABI contracts specify ownership, lifetime, alignment, aliasing,
  error returns, thread safety, interrupt safety and reentrancy.
- No implicit heap allocation, I/O, logging, locks or blocking in Core.
- When failure is possible, the API uses explicit status/results rather
  than silent truncation, unbounded retries or a hidden global error.

## Resource design

- Caller-provided buffers and explicit lengths are the default.
- Optional allocator interfaces are injected; no global default allocator.
- Numeric overflow, pointer-range validity and alignment constraints are
  documented and checked where practical.
- `volatile` is not a general synchronization primitive; MMIO, atomic
  and interrupt-safe APIs require explicit target-specific contracts.
- For each operation, document worst-case memory use and a complexity
  bound, plus WCET evidence if an application needs hard deadlines.

## Packaging policy

Packages can be added only when each has a clear dependency boundary,
specific requirements and tests. Avoid a single umbrella header that
forces unrelated dependencies on every consumer.
