#include <hps/memory/allocator.h>

typedef struct test_storage {
    unsigned char bytes[16];
    int in_use;
} test_storage;

static hps_alloc_status_t test_allocate(void *context, size_t size,
                                      size_t alignment, void **out)
{
    test_storage *storage;

    storage = (test_storage *)context;
    if (alignment != 1U) {
        return HPS_ALLOC_UNSUPPORTED_ALIGNMENT;
    }
    if (storage->in_use || size > sizeof storage->bytes) {
        return HPS_ALLOC_OUT_OF_MEMORY;
    }
    storage->in_use = 1;
    *out = storage->bytes;
    return HPS_ALLOC_OK;
}

static hps_alloc_status_t test_deallocate(void *context, void *memory,
                                        size_t size, size_t alignment)
{
    test_storage *storage;

    storage = (test_storage *)context;
    if (!storage->in_use || memory != storage->bytes ||
        size > sizeof storage->bytes || alignment != 1U) {
        return HPS_ALLOC_PROVIDER_ERROR;
    }
    storage->in_use = 0;
    return HPS_ALLOC_OK;
}

static hps_alloc_status_t test_bad_allocate(void *context, size_t size,
                                          size_t alignment, void **out)
{
    (void)context;
    (void)size;
    (void)alignment;
    *out = NULL;
    return HPS_ALLOC_OK;
}

static int test_contract(void)
{
    test_storage storage = { { 0 }, 0 };
    hps_allocator_t allocator;
    void *memory;

    allocator.context = &storage;
    allocator.allocate = test_allocate;
    allocator.deallocate = test_deallocate;
    memory = &storage;

    if (hps_allocator_allocate(&allocator, 0U, 1U, &memory) !=
        HPS_ALLOC_INVALID_ARGUMENT || memory != &storage) {
        return 1;
    }
    if (hps_allocator_allocate(&allocator, 4U, 3U, &memory) !=
        HPS_ALLOC_UNSUPPORTED_ALIGNMENT || memory != &storage) {
        return 2;
    }
    if (hps_allocator_allocate(&allocator, 4U, 2U, &memory) !=
        HPS_ALLOC_UNSUPPORTED_ALIGNMENT || memory != &storage) {
        return 3;
    }
    if (hps_allocator_allocate(&allocator, 17U, 1U, &memory) !=
        HPS_ALLOC_OUT_OF_MEMORY || memory != &storage) {
        return 4;
    }
    if (hps_allocator_allocate(&allocator, 4U, 1U, &memory) != HPS_ALLOC_OK ||
        memory != storage.bytes) {
        return 5;
    }
    if (hps_allocator_allocate(&allocator, 4U, 1U, &memory) !=
        HPS_ALLOC_OUT_OF_MEMORY || memory != storage.bytes) {
        return 6;
    }
    if (hps_allocator_deallocate(&allocator, memory, 4U, 1U) != HPS_ALLOC_OK) {
        return 7;
    }
    if (hps_allocator_deallocate(&allocator, memory, 4U, 1U) !=
        HPS_ALLOC_PROVIDER_ERROR) {
        return 8;
    }
    allocator.allocate = test_bad_allocate;
    memory = &storage;
    if (hps_allocator_allocate(&allocator, 4U, 1U, &memory) !=
        HPS_ALLOC_PROVIDER_ERROR || memory != &storage) {
        return 9;
    }
    if (hps_allocator_allocate(NULL, 4U, 1U, &memory) !=
        HPS_ALLOC_INVALID_ARGUMENT) {
        return 10;
    }
    if (hps_allocator_deallocate(&allocator, NULL, 4U, 1U) !=
        HPS_ALLOC_INVALID_ARGUMENT) {
        return 11;
    }
    return 0;
}

int main(void)
{
    return test_contract();
}
