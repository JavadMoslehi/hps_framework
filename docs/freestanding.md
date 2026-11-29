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

CTest additionally runs `hps_freestanding_no_external_symbols` after
the object is built. `tools/check_no_libc_symbols.py` uses the configured
toolchain's `nm -u` and **fails on any undefined external symbol**, not
just known libc functions. It also has a self-check test that verifies
undefined-symbol detection. A missing `nm` is a configure-time failure
when tests are enabled.

These checks establish only that the current probe object compiles in
freestanding mode without unresolved external references. The HPS core
is currently header-only (`INTERFACE`), so future compiled source files
**must be added to the same checks**. This does **not** prove that a final
firmware image is libc-free: a target-specific final link with startup,
linker script, and runtime constraints must still be verified, including
optimized builds and supported target architectures. Compiler-emitted
`memcpy`, `memmove`, `memset` and integer helper calls are not permitted
to pass unnoticed.

No safety certification, MISRA compliance or deterministic execution
guarantee follows from successful compilation alone.
