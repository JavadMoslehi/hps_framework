# Verification Matrix and Release Gates

## Verification layers, in order

1. Formatting, repository hygiene, headers, API and documentation checks.
2. C90 compile with GCC then Clang, strict warnings-as-errors.
3. C90 freestanding compile and expected-compile-failure tests.
4. Other C dialects and C++ interoperability, each compiler separately.
5. Unit, property-based, boundary and negative tests.
6. Integration, compatibility and ABI tests.
7. ASan/UBSan and static analysis on supported hosted runners.
8. Cross-compilation, undefined-symbol audit and target-specific link.
9. Target execution, fault injection, load, timing and stress testing.
10. Independent review of requirements, results and remaining deviations.

Tests that need Python, CTest, sanitizer runtimes or hosted process startup
are **hosted test infrastructure**, even when the library being tested is
freestanding. No contradiction is implied.

## Matrix axes

- Compiler: GCC, Clang; add vendor cross-compilers as qualified.
- C: C90 / C99 / C11 / C17 / C23 (draft variants clearly labeled).
- C++ interop: C++98 / 11 / 14 / 17 / 20 / 23.
- Environment: HOSTED / FREESTANDING_COMPILE / NO_LIBC_LINK.
- Build: STRICT_DEBUG / SANITIZED_HOSTED / RELEASE.
- Target: at least a representative ILP32, LP64 and embedded ABI once
  actual cross-toolchains and hardware are configured.

The existing `hps_freestanding_probe` is a **compile-only smoke check**;
it does not prove HPS-REQ-001 or qualify any target for release.

## Release evidence checklist

- Requirement IDs linked to tests and results.
- Clean status for the named compiler, dialect, target and build profile.
- Measured resource budget, performance baseline and regression tolerance.
- Public ABI/API changes reviewed and semver impact recorded.
- Static-analysis findings triaged; MISRA deviations recorded where used.
- Security and safety assumptions, exclusions and residual risks signed off.
- Reproducible artifacts and exact toolchain versions archived.

Never mark a row passing because only the host test matrix passed.
