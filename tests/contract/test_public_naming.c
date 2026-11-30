#include <hps/memory/allocator.h>
#include <hps/memory/region.h>

static hps_alloc_status_t test_allocate_cb(void *context, size_t size,
                                           size_t alignment, void **out)
{
    (void)size;
    (void)alignment;
    *out = context;
    return HPS_ALLOC_OK;
}

static hps_alloc_status_t test_deallocate_cb(void *context, void *memory,
                                             size_t size, size_t alignment)
{
    (void)context;
    (void)memory;
    (void)size;
    (void)alignment;
    return HPS_ALLOC_OK;
}

int main(void)
{
    struct hps_memory_region_s region;
    enum hps_memory_status_e region_status;
    struct hps_allocator_s allocator;
    enum hps_alloc_status_e alloc_status;
    hps_allocate_fn_t alloc_fn;
    hps_deallocate_fn_t dealloc_fn;

    region.data = (unsigned char *)0;
    region.size = 0U;
    region_status = HPS_MEMORY_OK;
    alloc_fn = test_allocate_cb;
    dealloc_fn = test_deallocate_cb;
    allocator.context = (void *)0;
    allocator.allocate = alloc_fn;
    allocator.deallocate = dealloc_fn;
    alloc_status = HPS_ALLOC_OK;

    return sizeof region == sizeof(hps_memory_region_t) &&
           sizeof allocator == sizeof(hps_allocator_t) &&
           region_status == HPS_MEMORY_OK &&
           alloc_status == HPS_ALLOC_OK ? 0 : 1;
}
