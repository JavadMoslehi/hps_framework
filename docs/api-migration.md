# HPS Foundation API Migration — Naming Revision

**Compatibility class:** breaking change for source code using HPS Memory
types, accepted only for the pre-stable `redesign/foundation` line.

## What changed

The public Memory typedefs and their C tags now follow
[NC-001](naming-conventions.md). See that file's mapping table.

Existing consumers need to replace old type names with `_t` forms. Example:

```c
#include <hps/memory/region.h>

void use_region(void *storage, size_t bytes)
{
    hps_memory_region_t region;
    hps_memory_status_t status;

    status = hps_memory_region_init(&region, storage, bytes);
    (void)status;
}
```

Function names, enum values, field names, and struct field order stay the
same. No old-name aliases are provided: supporting two public spellings
indefinitely increases the API surface and can hide migration failures.

## Impact and verification scope

- **Source API:** consumers referencing old typedefs or tags must update.
- **Binary layout:** no intentional field or callback ABI layout change;
  this **is not** a verified cross-compiler, cross-target ABI guarantee.
- **C linker symbols:** existing function names remain unchanged.
- **C++:** use the updated type names in interop code; never assume a C++
  type's mangled name or layout stays stable merely because C symbols do.
- **No-libc/freestanding:** typedef renames add no runtime dependencies.

Build each supported target after migrating consumers. Run GCC and Clang,
strict C89 first, then all newer standards, C++ interoperability and the
freestanding undefined-symbol audit. No regulated-industry compliance or
target-specific WCET claim follows from these tests alone.
