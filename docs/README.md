# HPS Engineering Documentation

> Status: **design baseline / not certified**. A documented requirement is
> not evidence that an implementation satisfies it.

HPS is a portable, freestanding-first, C-language systems framework with
a stable C ABI intended for use by C and C++ programs. Its purpose is to
reduce repeated low-level implementation work without hiding allocation,
blocking, undefined behavior or runtime dependencies.

## Reading order

1. [Purpose, users and exclusions](vision.md)
2. [Architecture and dependency rules](architecture.md)
3. [Language standards and capability policy](standards-policy.md)
4. [Numbered engineering requirements](requirements.md)
5. [Verification and release gates](verification.md)
6. [Assurance, MISRA and sector guidance](assurance.md)
7. [Feature specification template](templates/feature-spec.md)
8. [ADR-0001: Freestanding-first](adr/0001-freestanding-first.md)
   and [ADR-0002: Public naming](adr/0002-public-naming.md)
9. [Naming and public API convention (NC-001)](naming-conventions.md)
10. [Memory API naming migration](api-migration.md)
11. [Project handoff for maintainers and AI assistants](AI_HANDOFF.md)
12. [ByteView public API and memory contract](byte-view-contract.md)
13. [Byte Cursor sequential parsing contract](byte-cursor-contract.md)
14. [Borrowed buffers and shared operations (BD-001)](buffers-and-shared-operations.md)

## Claim vocabulary

All documentation, release notes and CI dashboards must distinguish:

| State | Meaning |
| --- | --- |
| PLANNED | Requirement accepted; not yet implemented. |
| IMPLEMENTED | Code exists; verification may be incomplete. |
| VERIFIED | Reproducible tests and evidence exist for named targets. |
| QUALIFIED | Independently reviewed for a named project/process scope. |
| UNSUPPORTED | Explicitly not available on a named configuration. |

No generic claim such as "aerospace certified", "MISRA compliant",
"zero-UB", "no-libc on every target", or "all C standards supported"
is permitted without scope, version, evidence and review authority.

## Repository integration rule

Each public module must have a feature specification and corresponding
requirements, tests, portability limits and dependency declaration. Each
change affecting an externally observable contract requires a documented
compatibility and ABI review.
