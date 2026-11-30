# HPS Naming Convention (NC-001)

**Status: ADOPTED — applies to all new HPS public declarations.**

This is the repository-wide source-level naming contract. Changes require a
reviewed architecture decision and an explicit migration plan. Consistent
spelling improves discoverability; **it does not itself guarantee safety,
performance, MISRA compliance or certification**.

## Public names

| Kind | Required spelling | Example |
| --- | --- | --- |
| Struct typedef | `hps_<domain>_<name>_t` | `hps_memory_region_t` |
| Union typedef | `hps_<domain>_<name>_t` | `hps_value_t` |
| Enum typedef | `hps_<domain>_<name>_t` | `hps_memory_status_t` |
| Struct tag | `hps_<domain>_<name>_s` | `struct hps_memory_region_s` |
| Union tag | `hps_<domain>_<name>_u` | `union hps_value_u` |
| Enum tag | `hps_<domain>_<name>_e` | `enum hps_memory_status_e` |
| Function pointer typedef | `hps_<action>_fn_t` | `hps_allocate_fn_t` |
| Callback field or variable | descriptive `*_cb` or `*_fn` | `receive_cb` |
| Public function | `hps_<domain>_<verb>[_<object>]` | `hps_memory_region_init` |
| Enum constant | `HPS_<DOMAIN>_<CONSTANT>` | `HPS_MEMORY_OK` |
| Public macro | `HPS_<DOMAIN>_<MACRO>` | `HPS_BEGIN_DECLS` |

All exported names use ASCII English and an HPS prefix. No reserved identifiers
(leading underscore + uppercase, double underscore, etc.). File-scope private
helpers may use `static` but should still use meaningful, conflict-free names.
Do not introduce a `#define` with lowercase `hps_` spelling.
The existing legacy C90 compatibility shims `bool`, `true`, and `false`
are narrow exceptions representing standard-language spellings; they must
not be used as precedent for unprefixed application-defined macros.

### Canonical ISO C90-compatible declaration

```c
typedef struct hps_memory_region_s {
    unsigned char *data;
    size_t size;
} hps_memory_region_t;

typedef enum hps_memory_status_e {
    HPS_MEMORY_OK = 0,
    HPS_MEMORY_INVALID_ARGUMENT = 1,
    HPS_MEMORY_OUT_OF_RANGE = 2
} hps_memory_status_t;

typedef hps_memory_status_t (*hps_memory_visit_fn_t)(
    void *context, const hps_memory_region_t *region);
```

Prefer `_fn_t` for *new function-pointer typedefs*; use `_cb` or `_fn` only
for fields/variables. A typedef identifier and its struct/enum tag have
different roles; giving them distinguishable suffixes also makes public
headers easier to read in C++.

### Portability qualification

The `_t` suffix is an HPS convention, **not a requirement of ISO C**. POSIX
reserves certain type names ending in `_t` for its implementation namespace;
projects seeking strict POSIX namespace compliance must review this policy
for the targeted environment. Do not describe `_t` as universally safe on all
platforms merely because a compiler accepts it.

## API rules accompanying names

1. Public headers under `include/hps/` must be independently includable in
   the claimed C and C++ modes. C functions use `HPS_BEGIN_DECLS` /
   `HPS_END_DECLS` to preserve C linkage in C++ translation units.
2. Contract documentation must cover ownership, validity, lifetime,
   alignment, allocation, blocking, concurrency and error behavior.
3. Give public enums stable explicit values when ABI- or protocol-visible.
   ISO C90 does not guarantee a fixed enum underlying representation across
   compilers; never use a raw enum as a serialized wire format.
4. Do not create redundant public aliases for the same type. A rename is a
   **source-compatibility change**, even if layout and C symbol names stay
   the same. Review API, ABI and C++ consumers before shipping.
5. Keep internal implementation-only typedefs outside the exported API.

## Application to this migration

The following *source-level* names change in this revision:

| Previous name | New name |
| --- | --- |
| `hps_memory_region` | `hps_memory_region_t` |
| `hps_memory_status` | `hps_memory_status_t` |
| `hps_alloc_status` | `hps_alloc_status_t` |
| `hps_allocator` | `hps_allocator_t` |
| `hps_allocate_fn` | `hps_allocate_fn_t` |
| `hps_deallocate_fn` | `hps_deallocate_fn_t` |

Corresponding tags change to `_s`/`_e`. Function names, enum constants,
callback field names and data layouts are unchanged. No compatibility aliases
are introduced during the foundation redesign. See
[api-migration.md](api-migration.md) for consequences and migration steps.
