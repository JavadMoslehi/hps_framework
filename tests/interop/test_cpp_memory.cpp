#include <hps/memory/region.h>

int main()
{
    unsigned char storage[4] = {0, 1, 2, 3};
    hps_memory_region_t region;
    hps_memory_region_t slice;

    if (hps_memory_region_init(&region, storage, sizeof storage) != HPS_MEMORY_OK) {
        return 1;
    }
    if (hps_memory_region_slice(&region, 1, 2, &slice) != HPS_MEMORY_OK) {
        return 2;
    }
    return slice.data == &storage[1] && slice.size == 2 ? 0 : 3;
}
