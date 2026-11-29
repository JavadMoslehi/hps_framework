/*
 * Compile-only freestanding smoke test.
 *
 * This translation unit intentionally has no main() and requires no
 * hosted-library API. It is compiled to an object, not executed or linked.
 */
#include <hps/base/types.h>
#include <hps/base/static_assert.h>



#if !HPS_ENV_KNOWN
#   error "HPS: Freestanding environment detection is unavailable"
#endif

#if !HPS_ENV_FREESTANDING
#   error "HPS: Expected freestanding environment"
#endif

#if HPS_ENV_HOSTED
#   error "HPS: Hosted environment detected unexpectedly"
#endif



#if !defined(__STDC_HOSTED__)
# error "HPS: Compiler did not report the hosted/freestanding environment"
#elif __STDC_HOSTED__ != 0
# error "HPS: Freestanding probe must be compiled with -ffreestanding"
#endif

HPS_STATIC_ASSERT(sizeof(size_t) > 0, freestanding_size_t);
HPS_STATIC_ASSERT(sizeof(uint32_t) * CHAR_BIT == 32,
                  freestanding_uint32);

#if HPS_HAS_UINT64
HPS_STATIC_ASSERT(sizeof(uint64_t) * CHAR_BIT == 64,
                  freestanding_uint64);
#endif

/* External linkage makes it less likely for a build to silently skip us. */
unsigned int hps_freestanding_probe(unsigned int value);

unsigned int hps_freestanding_probe(unsigned int value)
{
    return value + 1U;
}
