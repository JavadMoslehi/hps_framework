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
8. [Architecture decision records](adr/0001-freestanding-first.md)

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
