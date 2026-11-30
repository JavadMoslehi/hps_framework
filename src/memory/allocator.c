#include <hps/memory/allocator.h>

static int hps_allocator_valid_alignment(size_t alignment) {
    return alignment != 0U
    && (alignment & (alignment - 1U)) == 0U;
}

hps_alloc_status_t hps_allocator_allocate(const hps_allocator_t *allocator,
                                        size_t size, size_t alignment,
                                        void **out) {
    hps_alloc_status_t status;
    void *result;
    if (allocator == NULL
        || allocator->allocate == NULL
        || out == NULL
        || size == 0U) {
        return HPS_ALLOC_INVALID_ARGUMENT;
    }
    if (!hps_allocator_valid_alignment(alignment)) {
        return HPS_ALLOC_UNSUPPORTED_ALIGNMENT;
    }

    result = NULL;
    status = allocator->allocate(allocator->context, size, alignment, &result);
    if (status != HPS_ALLOC_OK) {
        return status;
    }
    if (result == NULL) {
        return HPS_ALLOC_PROVIDER_ERROR;
    }

    /* Alignment itself is a provider obligation, not portable to verify
     * from an arbitrary pointer under strict C90. */
    *out = result;
    return HPS_ALLOC_OK;
}

hps_alloc_status_t hps_allocator_deallocate(const hps_allocator_t *allocator,
                                          void *memory, size_t size,
                                          size_t alignment) {
    if (allocator == NULL || allocator->deallocate == NULL ||
        memory == NULL || size == 0U) {
        return HPS_ALLOC_INVALID_ARGUMENT;
    }
    if (!hps_allocator_valid_alignment(alignment)) {
        return HPS_ALLOC_UNSUPPORTED_ALIGNMENT;
    }
    return allocator->deallocate(allocator->context, memory, size, alignment);
}
