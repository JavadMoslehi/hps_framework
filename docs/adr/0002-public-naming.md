# ADR-0002: Adopt a Unified Public Naming Convention

**Status:** Accepted for `redesign/foundation`.

## Context

Public Memory declarations originally used bare names such as
`hps_memory_region`, while other components were expected to use `_t`
typedefs. Multiple spellings make APIs harder to discover and maintain.
The framework has not yet declared a stable public API release.

## Decision

Adopt [NC-001](../naming-conventions.md) as the default contract for all
new public symbols. Public typedefs end `_t`, tags end `_s`/`_u`/`_e`,
callback typedefs end `_fn_t`, functions begin `hps_`, and macros and enum
constants begin `HPS_`.

Migrate existing Memory public type names as documented in
[the migration guide](../api-migration.md). Do not add aliases for the
previous names at this pre-stable stage.

## Consequences

- Stronger consistency and easier search/review.
- Deliberate source compatibility break for early Memory consumers.
- No intentional C function symbol or data layout change; no cross-target
  ABI equivalence claim is made.
- `_t` requires a POSIX namespace compatibility review on targets where
  such conformance is an independent requirement.
- Changing this accepted convention in the future requires a replacement
  ADR, a migration plan, and maintainer review; "immutable" means controlled
  architecture governance, not an unchangeable property of ISO C.
