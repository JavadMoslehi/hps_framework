/*
* HPS Execution Environment Detection Test
 *
 * Requirements:
 *   - ISO C90 compatibility.
 *   - No runtime library calls.
 *   - No dynamic allocation.
 */

#include <hps/base/language.h>

#if HPS_ENV_KNOWN

# if HPS_ENV_HOSTED == HPS_ENV_FREESTANDING
#  error "HPS: Invalid execution environment classification"
# endif

#else

# if HPS_ENV_HOSTED || HPS_ENV_FREESTANDING
#  error "HPS: Unknown environment must not be classified"
# endif

#endif

int main(void)
{
    return 0;
}
