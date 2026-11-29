# Language and Capability Policy

## Modern where available, honest where unavailable

Use the strongest **standard** language and compiler capability that the
consumer selected. Do not make C90 code silently depend on C11, or claim
an extension is ISO C90. Prefer compiler-verified capabilities to a guessed
platform, vendor, bit width or language-version assumption.

### Three capability tiers

| Tier | Policy | Example |
| --- | --- | --- |
| COMMON | C90-compatible public base for all supported profiles | `size_t` via `<stddef.h>` |
| CONDITIONAL | Available only after compile-time capability check | exact `uint64_t`, atomics |
| MODERN | Explicitly restricted to a newer language/target | C11 atomics, newer alignment features |

Fallbacks are allowed only if they preserve the promised semantics, size,
alignment, ABI and failure behavior. Otherwise either disable the feature
with a clear diagnostic or expose a **differently named** capability with
an explicitly different contract. No fake atomics, TLS, mutexes, `bool`
semantics, floating-point formats, integer widths or `uintptr_t` types.

## Supported dialects and exceptions

- C verification: C90, C99, C11, C17/C18, C23 (and explicitly labeled
  draft C2x where a compiler does not implement the final mode).
- C++ consumers: test distinct C++98, C++11, C++14, C++17, C++20 and C++23
  dialects. C++ compatibility does **not** imply automatic layout/ABI
  equivalence between distinct compilers, standard libraries or targets.
- Core source compatibility with C90 is a deliberate minimum for the
  common layer, **not** a ban on separately isolated modern modules.
- Portable standard APIs are preferred over compiler-specific extensions;
  extensions require an approved and tested backend plus documented scope.
- Native C23 `bool` and older compatibility behavior must be tested
  separately; C90 `unsigned char` emulation is not native Boolean ABI.
- Use `<stddef.h>` for `size_t` / `ptrdiff_t`, and `<stdint.h>` where
  guaranteed. A legacy fixed-width fallback is opt-in and width-checked.
- No 64-bit integer type is mandatory unless the feature contract needs
  it and the target can provide it with the required semantics.

## Build-selection rules

Do not change a module's semantics only because a newer compiler happens
to be installed. Compile-time options, capability flags and implementation
choices are recorded in the build manifest. An unsupported combination
fails configuration or explicitly disables the conditional feature.

Priority: **correctness > predictable behavior > verified portability >
maintainability > measured performance > convenience**.
