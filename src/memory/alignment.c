#include <hps/memory/alignment.h>
hps_memory_status_t hps_memory_align_up_offset(const size_t value,
                                              const size_t alignment,
                                              size_t *out) {
    size_t remainder = 0;
    size_t increment = 0;
    if (out == NULL || alignment == 0U) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }
    remainder = value % alignment;
    if (remainder == 0U) {
        *out = value;
        return HPS_MEMORY_OK;
    }
    increment = alignment - remainder;
    if (increment > (size_t)-1 - value) {
        return HPS_MEMORY_OUT_OF_RANGE;
    }

    *out = value + increment;
    return HPS_MEMORY_OK;
}
