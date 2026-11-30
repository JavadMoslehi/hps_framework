# HPS Framework

**High-Performance and Safe C Framework** — an evolving, freestanding-first
systems programming library, targeting a small C-compatible foundation and
explicitly gated modern features.

> **Development status:** foundation under redesign. HPS is not certified
> for safety-critical use and must not be represented as such.

## Why HPS?

HPS aims to provide reusable low-level types, memory utilities, data views,
containers and algorithms with clear contracts for allocation, ownership,
errors, target capabilities and resource use. Its stable C interfaces are
intended to be callable from C++ without requiring C++ runtime facilities.

## Engineering policy

- Strict ISO C90 compatibility for the shared foundation; use newer
  language features in **separately gated** modules when genuinely useful.
- Verify C90/C99/C11/C17/C23, GCC/Clang and C++ interop by explicit matrix.
- Freestanding-first Core; no mandatory heap, libc, operating-system APIs
  or hidden initialization.
- Public types must match target ABI. Unsupported features are disabled
  instead of simulated by behaviorally incompatible fallbacks.
- Evidence-backed correctness, measurable performance and a traceable
  release process take priority over feature count.

## Documentation

Start with the [engineering documentation index](docs/README.md).
It links vision, architecture, numbered requirements, standards policy,
release verification gates and domain-specific assurance guidance.

Contributors and coding assistants should read the
[project handoff](docs/AI_HANDOFF.md),
[public API naming rules](docs/naming-conventions.md), and
[Memory API migration note](docs/api-migration.md).
For the freestanding read-only and mutable data views, see the
[ByteView contract](docs/byte-view-contract.md).
For sequential parsing, see the
[Byte Cursor contract](docs/byte-cursor-contract.md).
For shared byte-array and C-string algorithms, zero-allocation buffers,
string views and hexadecimal codecs, read the
[borrowed buffer and shared operations contract](docs/buffers-and-shared-operations.md).

## Important scope limitation

Passing `-ffreestanding` compile tests is not proof of a fully no-libc
binary. Product-specific linking, target validation and an appropriate
assurance process are required before safety-critical deployment.
