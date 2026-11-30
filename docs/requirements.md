# Engineering Requirements Register

Every requirement has a unique ID, a verifiable statement, a target
scope, an owner and evidence. The requirements below are proposed design
rules, **not assertions of current implementation completeness**.

| ID | Mandatory requirement | Verification expectation |
| --- | --- | --- |
| HPS-REQ-001 | Core does not require libc, heap or OS APIs at link time for each claimed target | Link audit; unresolved symbols |
| HPS-REQ-002 | Public API obeys documented C and C++ dialect support | Compiler matrix; header isolation |
| HPS-REQ-003 | No unsupported implicit compiler extensions | `-pedantic-errors`, feature tests |
| HPS-REQ-004 | Integer types have verified width/range; optional types are gated | Static assertions; negative tests |
| HPS-REQ-005 | All public calls state ownership, lifetime, alignment and alias rules | API checklist and review |
| HPS-REQ-006 | No hidden allocation, blocking, I/O or global mutable state in Core | Source audit; dependency checks |
| HPS-REQ-007 | Integer and pointer arithmetic have defined overflow/error policies | Boundary and property tests |
| HPS-REQ-008 | No intentional undefined behavior in supported contracts | Sanitizers, analysis, audit |
| HPS-REQ-009 | Error paths are deterministic and documented | Fault injection; negative tests |
| HPS-REQ-010 | Concurrency and interrupt safety are explicit API attributes | Stress tests / target review |
| HPS-REQ-011 | Resource use and algorithmic complexity are bounded/documented | Benchmarks, memory profiling |
| HPS-REQ-012 | Public ABI and release compatibility follow versioned rules | ABI comparison and conformance |
| HPS-REQ-013 | No runtime initialization or teardown happens implicitly | Link/runtime inspection |
| HPS-REQ-014 | Target architecture, endian, alignment and data model are verified | Cross-compile; target tests |
| HPS-REQ-015 | Security-sensitive operations define threat model and misuse behavior | Adversarial tests/review |
| HPS-REQ-016 | Safety-related defects and deviations are traceable and reviewed | Requirements ↔ tests ↔ defects |
| HPS-REQ-017 | Build inputs and tool versions are reproducible | Pinned CI matrix / manifests |
| HPS-REQ-018 | Public documentation does not imply certification without evidence | Release gate review |
| HPS-REQ-019 | New fallback preserves semantics or uses a different public contract | Capability / ABI review |
| HPS-REQ-020 | No new package bypasses Core layering and dependency rules | Dependency graph check |
| HPS-REQ-021 | Public identifiers follow the adopted NC-001 naming convention | `hps_public_naming`; C/C++ contract compilation; API review |
| HPS-REQ-022 | Borrowed byte views never allocate, copy buffers, or read outside validated bounds | ByteView unit/C++ tests; freestanding symbol audit |
| HPS-REQ-023 | Mutable byte views write at most one in-bounds byte per set call, preserve outputs on errors and never assume exclusive ownership | Mutable ByteView boundary/C++ tests; freestanding symbol audit |
| HPS-REQ-024 | Read-only byte cursors validate every advance and leave position and independent outputs unchanged on all failures | Cursor unit/C++ boundary tests; freestanding symbol audit |

## Severity and exception governance

- A violation of an **MUST** requirement blocks release for affected scope.
- Deviations require a written justification, impact analysis, owner,
  review date, mitigation and proof that the affected target is safe.
- Warnings-as-errors are required on designated compilers; warning
  suppression requires a narrowly scoped recorded deviation.
- Compiler and analyzer success never substitutes for requirements review.
