#include <hps/memory/allocator.h>
#include <hps/memory/region.h>

int main()
{
    hps_memory_region_t region;
    struct hps_memory_region_s tagged_region;
    hps_allocator_t allocator;
    hps_memory_status_t memory_status = HPS_MEMORY_OK;
    hps_alloc_status_t alloc_status = HPS_ALLOC_OK;

    region.data = 0;
    region.size = 0;
    tagged_region = region;
    allocator.context = 0;
    allocator.allocate = 0;
    allocator.deallocate = 0;

    return tagged_region.data == 0 && tagged_region.size == 0 &&
           allocator.allocate == 0 && memory_status == HPS_MEMORY_OK &&
           alloc_status == HPS_ALLOC_OK ? 0 : 1;
}
