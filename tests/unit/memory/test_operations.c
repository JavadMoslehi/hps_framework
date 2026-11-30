#include <hps/memory/operations.h>

static int test_copy_fill_compare(void)
{
    unsigned char source[4] = { 0U, 1U, 2U, 255U };
    unsigned char destination[4] = { 4U, 4U, 4U, 4U };
    int order;

    if (hps_memory_copy(destination, source, sizeof source) != HPS_MEMORY_OK ||
        destination[0] != 0U || destination[3] != 255U ||
        hps_memory_copy(NULL, NULL, 0U) != HPS_MEMORY_OK ||
        hps_memory_copy(NULL, source, 1U) != HPS_MEMORY_INVALID_ARGUMENT ||
        hps_memory_copy(destination, NULL, 1U) != HPS_MEMORY_INVALID_ARGUMENT) {
        return 1;
    }
    order = 50;
    if (hps_memory_compare(source, destination, sizeof source, &order) !=
        HPS_MEMORY_OK || order != 0 ||
        hps_memory_compare(NULL, NULL, 0U, &order) != HPS_MEMORY_OK ||
        order != 0) {
        return 2;
    }
    destination[3] = 4U;
    if (hps_memory_compare(source, destination, sizeof source, &order) !=
        HPS_MEMORY_OK || order != 1 ||
        hps_memory_compare(destination, source, sizeof source, &order) !=
        HPS_MEMORY_OK || order != -1) {
        return 3;
    }
    order = 50;
    if (hps_memory_compare(NULL, source, 1U, &order) !=
        HPS_MEMORY_INVALID_ARGUMENT || order != 50 ||
        hps_memory_compare(source, source, 1U, NULL) !=
        HPS_MEMORY_INVALID_ARGUMENT) {
        return 4;
    }
    if (hps_memory_fill(destination, 9U, sizeof destination) != HPS_MEMORY_OK ||
        destination[0] != 9U || destination[3] != 9U ||
        hps_memory_fill(NULL, 0U, 0U) != HPS_MEMORY_OK ||
        hps_memory_fill(NULL, 0U, 1U) != HPS_MEMORY_INVALID_ARGUMENT) {
        return 5;
    }
    return 0;
}

static int test_move_within(void)
{
    unsigned char bytes[6] = { 1U, 2U, 3U, 4U, 5U, 6U };

    if (hps_memory_move_within(bytes, sizeof bytes, 2U, 0U, 4U) !=
        HPS_MEMORY_OK || bytes[0] != 1U || bytes[1] != 2U ||
        bytes[2] != 1U || bytes[3] != 2U ||
        bytes[4] != 3U || bytes[5] != 4U) {
        return 1;
    }
    if (hps_memory_move_within(bytes, sizeof bytes, 0U, 2U, 4U) !=
        HPS_MEMORY_OK || bytes[0] != 1U || bytes[1] != 2U ||
        bytes[2] != 3U || bytes[3] != 4U) {
        return 2;
    }
    if (hps_memory_move_within(bytes, sizeof bytes, 1U, 1U, 5U) !=
        HPS_MEMORY_OK ||
        hps_memory_move_within(bytes, sizeof bytes, 6U, 6U, 0U) !=
        HPS_MEMORY_OK ||
        hps_memory_move_within(NULL, 0U, 0U, 0U, 0U) != HPS_MEMORY_OK) {
        return 3;
    }
    if (hps_memory_move_within(bytes, sizeof bytes, 4U, 0U, 3U) !=
        HPS_MEMORY_OUT_OF_RANGE ||
        hps_memory_move_within(bytes, sizeof bytes, 0U, 4U, 3U) !=
        HPS_MEMORY_OUT_OF_RANGE ||
        hps_memory_move_within(bytes, sizeof bytes, (size_t)-1, 0U, 1U) !=
        HPS_MEMORY_OUT_OF_RANGE ||
        hps_memory_move_within(NULL, 2U, 0U, 0U, 0U) !=
        HPS_MEMORY_INVALID_ARGUMENT || bytes[0] != 1U || bytes[3] != 4U) {
        return 4;
    }
    return 0;
}

int main(void)
{
    int result;

    result = test_copy_fill_compare();
    if (result != 0) {
        return result;
    }
    result = test_move_within();
    if (result != 0) {
        return result + 20;
    }
    return 0;
}
