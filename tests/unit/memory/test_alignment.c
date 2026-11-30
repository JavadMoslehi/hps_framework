#include <hps/memory/alignment.h>

static int test_valid_offsets(void)
{
    size_t result;

    result = 99U;
    if (hps_memory_align_up_offset(0U, 8U, &result) != HPS_MEMORY_OK ||
        result != 0U) {
        return 1;
    }
    if (hps_memory_align_up_offset(8U, 8U, &result) != HPS_MEMORY_OK ||
        result != 8U) {
        return 2;
    }
    if (hps_memory_align_up_offset(9U, 8U, &result) != HPS_MEMORY_OK ||
        result != 16U) {
        return 3;
    }
    if (hps_memory_align_up_offset(10U, 3U, &result) != HPS_MEMORY_OK ||
        result != 12U) {
        return 4;
    }
    if (hps_memory_align_up_offset(123U, 1U, &result) != HPS_MEMORY_OK ||
        result != 123U) {
        return 5;
    }
    return 0;
}

static int test_invalid_offsets(void)
{
    size_t result;
    size_t max_value;

    max_value = (size_t)-1;
    result = 17U;
    if (hps_memory_align_up_offset(1U, 0U, &result) !=
        HPS_MEMORY_INVALID_ARGUMENT || result != 17U) {
        return 1;
    }
    if (hps_memory_align_up_offset(1U, 8U, NULL) !=
        HPS_MEMORY_INVALID_ARGUMENT) {
        return 2;
    }
    if (hps_memory_align_up_offset(max_value - 1U, max_value, &result) !=
        HPS_MEMORY_OK || result != max_value) {
        return 3;
    }
    result = 17U;
    if (hps_memory_align_up_offset(max_value, max_value - 1U, &result) !=
        HPS_MEMORY_OUT_OF_RANGE || result != 17U) {
        return 4;
    }
    return 0;
}

int main(void)
{
    int result;

    result = test_valid_offsets();
    if (result != 0) {
        return result;
    }
    result = test_invalid_offsets();
    if (result != 0) {
        return result + 10;
    }
    return 0;
}
