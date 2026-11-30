#include <hps/memory/region.h>

static int test_init(void)
{
    unsigned char bytes[8];
    hps_memory_region_t region;
    hps_memory_region_t previous;

    region.data = bytes;
    region.size = sizeof bytes;
    previous = region;

    if (hps_memory_region_init(NULL, bytes, sizeof bytes) !=
        HPS_MEMORY_INVALID_ARGUMENT) {
        return 1;
    }
    if (hps_memory_region_init(&region, NULL, 1U) !=
        HPS_MEMORY_INVALID_ARGUMENT) {
        return 2;
    }
    if (region.data != previous.data || region.size != previous.size) {
        return 3;
    }
    if (hps_memory_region_init(&region, NULL, 0U) != HPS_MEMORY_OK) {
        return 4;
    }
    if (region.data != NULL || region.size != 0U) {
        return 5;
    }
    if (hps_memory_region_init(&region, bytes, sizeof bytes) != HPS_MEMORY_OK) {
        return 6;
    }
    return region.data == bytes && region.size == sizeof bytes ? 0 : 7;
}

static int test_slice(void)
{
    unsigned char bytes[8];
    hps_memory_region_t source;
    hps_memory_region_t result;

    if (hps_memory_region_init(&source, bytes, sizeof bytes) != HPS_MEMORY_OK) {
        return 1;
    }
    if (hps_memory_region_slice(&source, 3U, 4U, &result) != HPS_MEMORY_OK) {
        return 2;
    }
    if (result.data != &bytes[3] || result.size != 4U) {
        return 3;
    }
    if (hps_memory_region_slice(&source, 8U, 0U, &result) != HPS_MEMORY_OK) {
        return 4;
    }
    if (result.data != &bytes[8] || result.size != 0U) {
        return 5;
    }
    if (hps_memory_region_slice(&source, 9U, 0U, &result) !=
        HPS_MEMORY_OUT_OF_RANGE) {
        return 6;
    }
    if (hps_memory_region_slice(&source, 7U, (size_t)-1, &result) !=
        HPS_MEMORY_OUT_OF_RANGE) {
        return 7;
    }
    if (result.data != &bytes[8] || result.size != 0U) {
        return 8;
    }
    if (hps_memory_region_slice(&source, 2U, 3U, &source) != HPS_MEMORY_OK) {
        return 9;
    }
    if (source.data != &bytes[2] || source.size != 3U) {
        return 10;
    }
    if (hps_memory_region_slice(NULL, 0U, 0U, &result) !=
        HPS_MEMORY_INVALID_ARGUMENT) {
        return 11;
    }
    if (hps_memory_region_slice(&source, 0U, 0U, NULL) !=
        HPS_MEMORY_INVALID_ARGUMENT) {
        return 12;
    }
    if (hps_memory_region_init(&source, NULL, 0U) != HPS_MEMORY_OK) {
        return 13;
    }
    if (hps_memory_region_slice(&source, 0U, 0U, &result) != HPS_MEMORY_OK) {
        return 14;
    }
    return result.data == NULL && result.size == 0U ? 0 : 15;
}

int main(void)
{
    int result;

    result = test_init();
    if (result != 0) {
        return result;
    }
    result = test_slice();
    if (result != 0) {
        return result + 20;
    }
    return 0;
}
