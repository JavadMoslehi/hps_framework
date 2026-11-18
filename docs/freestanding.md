# HPS Freestanding Core — initial policy

The C89–C23 core must not require operating-system services, a heap,
hosted I/O, or libc functions. Headers such as `<stddef.h>`, `<limits.h>`,
and (where supported) `<stdint.h>` are permitted: header use alone does
not create an external runtime dependency.

## Integer and ABI policy

- Obtain `size_t` and `ptrdiff_t` from `<stddef.h>`; never redeclare them.
- Prefer toolchain-provided `<stdint.h>` integer typedefs.
- `HPS_LEGACY_NO_STDINT` is an explicit C90/C++98 opt-in and must be used
  consistently throughout a translation unit; do not mix its fallback
  typedefs with unrelated system headers that declare the same names.
- The current fallback *requires* exact 8-, 16- and 32-bit signed and
  unsigned storage types. It rejects targets on which they are absent.
- `HPS_HAS_UINT64` is 1 only if the standard header supplies the exact
  64-bit typedefs, or if the legacy fallback proves that `long` is exactly
  64 bits with the required signed range. Algorithms needing those types
  must guard their declarations and implementations.
- Do not replace `uint64_t` with a structure. That would change its
  operators, calling convention, size/alignment and ABI.

## Build and verification policy

The ordinary host executable tests remain hosted because CTest, Python,
sanitizers and process startup may need a runtime. Separately, each
GCC/Clang language-standard build compiles `hps_freestanding_probe`
with `-ffreestanding -fno-builtin` into an object **without linking**.
For C90 this probe explicitly selects the legacy integer fallback.

This proves source compilation under the selected freestanding compiler
mode. It **does not** prove that optimized production objects or final
firmware contain no libc/compiler-runtime references. A later target-
specific check must inspect undefined symbols (e.g. with `nm -u`),
link with the actual startup/linker script and runtime policy, and test
on the target architecture. Compiler-emitted `memcpy`, `memmove`, `memset`
and integer-helper calls require deliberate handling.

No safety certification, MISRA compliance or deterministic execution
guarantee follows from successful compilation alone.
