#ifndef HPS_MEMORY_ALLOCATOR_H
#define HPS_MEMORY_ALLOCATOR_H

/*
 * Freestanding allocator callback protocol (not a heap implementation).
 * The caller supplies every callback and owns the allocator context.
 */
#include <hps/base/types.h>

HPS_BEGIN_DECLS

typedef enum hps_alloc_status_e {
    HPS_ALLOC_OK = 0,
    HPS_ALLOC_INVALID_ARGUMENT = 1,
    HPS_ALLOC_OUT_OF_MEMORY = 2,
    HPS_ALLOC_UNSUPPORTED_ALIGNMENT = 3,
    HPS_ALLOC_PROVIDER_ERROR = 4
} hps_alloc_status_t;

/*
 * On success, allocate writes a non-NULL pointer aligned to `alignment`.
 * `size` and `alignment` are nonzero; `alignment` is a power of two.
 * Callback failures must not create allocations requiring caller cleanup.
 */
typedef hps_alloc_status_t (*hps_allocate_fn_t)(void *context,
                                             size_t size,
                                             size_t alignment,
                                             void **out);

/*
 * Release exactly an allocation previously returned by the same provider.
 * The original size and alignment must be passed unchanged. A successful
 * release invalidates every alias to the allocation.
 */
typedef hps_alloc_status_t (*hps_deallocate_fn_t)(void *context,
                                               void *memory,
                                               size_t size,
                                               size_t alignment);

typedef struct hps_allocator_s {
    void *context;
    hps_allocate_fn_t allocate;
    hps_deallocate_fn_t deallocate;
} hps_allocator_t;

/* No implicit allocation, OS call, or libc call. */
hps_alloc_status_t hps_allocator_allocate(const hps_allocator_t *allocator,
                                        size_t size, size_t alignment,
                                        void **out);

hps_alloc_status_t hps_allocator_deallocate(const hps_allocator_t *allocator,
                                          void *memory, size_t size,
                                          size_t alignment);

HPS_END_DECLS

#endif /* HPS_MEMORY_ALLOCATOR_H */
