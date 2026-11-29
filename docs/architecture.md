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

## Public interfaces

- Public headers live under `include/hps/` and compile independently.
- Implementation-only details use `detail/` or `src/` and are not stable API.
- C-callable functions use the project's C++ linkage macros.
- All externally visible names use documented `hps_` / `HPS_` prefixes.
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
