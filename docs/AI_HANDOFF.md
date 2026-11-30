# HPS Project Handoff for Human Maintainers and AI Coding Assistants

Read **before editing**. This file conveys the project contract regardless
of the assistant/vendor used; it does not authorize destructive operations.

## Objective and current scope

HPS is a high-performance, safe-by-design, freestanding-first C systems
framework with C-linkage interfaces usable by C++ applications. It aims to
support constrained embedded systems through larger Linux/telecom systems.
Automotive, aerospace, avionics and medical suitability are design goals;
the framework is **not safety-certified**.
The first integration target is a POS-style UI, initially exercised using
Linux/Windows terminal adapters and later vendor-specific HAL backends;
Core and ByteView remain wholly independent of that optional UI.

## Non-negotiable requirements

1. **Freestanding Core / no mandatory libc or OS:** no hidden `malloc`,
   `free`, I/O, logging, locks, file operations, threads, exceptions or heap
   initialization. Hosted adapters must be optional and dependency-separated.
   `-ffreestanding` is necessary testing but insufficient proof; audit object
   undefined symbols, then perform a target-specific final-link review.
2. **C89 first:** shared Base/Memory code must compile under strict ISO
   C90 (`-std=c90 -pedantic-errors` with warnings-as-errors). Gate modern
   functionality by supported standard/capability; do not smuggle extensions
   into legacy builds. Check distinct C++98+ consumers.
3. **Correct fallbacks only:** prefer `<stddef.h>`, `<limits.h>`, standard
   `<stdint.h>`/`<stdbool.h>` when available. No fabricated `uint64_t`,
   atomics, pointer alignment, `bool` ABI, synchronization or runtime
   guarantees. A fallback may exist only with proven constraints.
4. **Resource and safety contracts:** explicit ownership, lifetime, sizes,
   alignment, aliasing, overflow checks, failure states, worst-case resource
   behavior, concurrency/reentrancy and ISR restrictions as appropriate.
5. **Naming:** follow [NC-001](naming-conventions.md) for all new public
   types/functions/macros; review source/ABI impact of any rename.
6. **Controlled interfaces:** public headers in `include/hps/`; private
   implementation details in `src/` or guarded `detail/` headers.
7. **Evidence over claims:** strict builds, unit tests, interop, negative
   compile tests, static analysis, sanitizer checks and no-libc object audits
   are required where applicable. Neither passing tests nor MISRA-inspired
   coding means software is formally certified.

## Project map

| Path | Responsibility |
| --- | --- |
| `include/hps/base/` | C/C++ language, types, assert contracts |
| `include/hps/memory/` | Public memory region, alignment, allocator contracts |
| `src/memory/` | Production memory algorithms; no hosted calls |
| `include/hps/bytes/`, `src/bytes/` | Borrowed read-only/mutable byte views, cursor and caller-backed buffer |
| `include/hps/string/`, `src/string/` | Borrowed character sequences without implied NUL termination |
| `include/hps/cstr/`, `src/cstr/` | Caller-backed C-string buffer with NUL invariant |
| `include/hps/codec/`, `src/codec/` | Bounded binary/text representations, currently octet Hex |
| `tests/unit/` | Functional and boundary tests |
| `tests/portability/` | Strict dialect and freestanding compilation checks |
| `tests/interop/` | C++98+ use of C interfaces |
| `tests/static_analysis/`, `tests/sanitizers/` | Verification probes |
| `cmake/`, `CMakeLists.txt`, `CMakePresets.json` | Build profiles and gates |
| `tools/` | Matrix runner and independent validation scripts |
| `docs/` | Specifications, ADRs, requirements, release evidence |

## Mandatory workflow for any change

1. Inspect current Git branch/status and files. Preserve uncommitted work.
2. Identify public contract, preconditions, invariants, effects on C89,
   newer standards, C++ linkage, API/ABI and freestanding/no-libc guarantees.
3. Implement the smallest correct change. Update header, source, tests and
   docs together. Reject behaviorally incorrect fallback implementations.
4. Run `python3 tools/build_matrix.py --c89-only` **before** the full matrix.
   If it passes, run `python3 tools/build_matrix.py --all`. Include static
   analysis and the undefined-symbol check where configured.
5. Record what actually passed and which tools could not be run; do not
   invent test results. Audit warning suppression and release-mode tests.
6. Return complete updated `CMakeLists.txt` whenever CMake changes, because
   the maintainer explicitly requires the full build script.
7. Commit/push only on explicit request; preserve baseline/history. Never
   rewrite user data or discard modifications merely to make a build green.

## Design-review checklist

- Is a standard feature or platform detail assumed without a capability test?
- Are integer operations overflow-safe? Are pointer arithmetic, alignment,
  aliasing and object lifetimes well-defined in the selected ISO C dialect?
- Can operations allocate, block, recurse, access shared mutable state or
  consume unbounded memory/time?
- Is every failure path tested and are output parameters preserved as
  documented?
- Can each public header be independently included in C89 and C++98?
- Are interfaces and docs named according to NC-001? Is a breaking change
  called out in release/migration notes?

## Read next

Start with [docs/README.md](README.md), then [vision.md](vision.md),
[architecture.md](architecture.md), [standards-policy.md](standards-policy.md),
[memory-contract.md](memory-contract.md), [verification.md](verification.md),
[assurance.md](assurance.md) and [api-migration.md](api-migration.md).
If documentation and source code conflict, report it; do not silently
interpret the discrepancy as permission to weaken requirements.

For new array or string APIs, read
[buffers-and-shared-operations.md](buffers-and-shared-operations.md) first.
Do not duplicate overlap movement in byte arrays and strings, fabricate
ownership from a copied descriptor, or emit hidden libc calls.
