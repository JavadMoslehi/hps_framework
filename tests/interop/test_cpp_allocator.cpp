#include <hps/memory/allocator.h>

static hps_alloc_status_t allocate_one(void *context, size_t size,
                                      size_t alignment, void **out)
{
    if (size != 1 || alignment != 1) {
        return HPS_ALLOC_UNSUPPORTED_ALIGNMENT;
    }
    *out = context;
    return HPS_ALLOC_OK;
}

static hps_alloc_status_t deallocate_one(void *context, void *memory,
                                        size_t size, size_t alignment)
{
    return context == memory && size == 1 && alignment == 1 ?
        HPS_ALLOC_OK : HPS_ALLOC_PROVIDER_ERROR;
}

int main()
{
    unsigned char byte = 0;
    hps_allocator_t allocator;
    void *memory = 0;

    allocator.context = &byte;
    allocator.allocate = allocate_one;
    allocator.deallocate = deallocate_one;

    if (hps_allocator_allocate(&allocator, 1, 1, &memory) != HPS_ALLOC_OK ||
        memory != &byte) {
        return 1;
    }
    return hps_allocator_deallocate(&allocator, memory, 1, 1) ==
        HPS_ALLOC_OK ? 0 : 2;
}
