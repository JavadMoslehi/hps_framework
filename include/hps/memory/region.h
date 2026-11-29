#ifndef HPS_MEMORY_REGION_H
#define HPS_MEMORY_REGION_H

/*
 * Non-owning, mutable byte region. No allocation, freeing, libc or OS calls.
 * The caller owns the storage for the entire lifetime of every region.
 * No alignment beyond unsigned char is promised by this API.
 */

#include <hps/base/types.h>

HPS_BEGIN_DECLS

typedef struct hps_memory_region {
    unsigned char *data;
    size_t size;
} hps_memory_region;

typedef enum hps_memory_status {
    HPS_MEMORY_OK = 0,
    HPS_MEMORY_INVALID_ARGUMENT = 1,
    HPS_MEMORY_OUT_OF_RANGE = 2
} hps_memory_status;

/* On failure, *out is unchanged. NULL storage is valid only with size 0. */
hps_memory_status hps_memory_region_init(hps_memory_region *out,
                                         void *storage, size_t size);

/*
 * Select [offset, offset + size) with overflow-safe bounds checks.
 * source and out may be the same region. On failure, *out is unchanged.
 * A zero-sized region with NULL storage can only be sliced at offset 0.
 */
hps_memory_status hps_memory_region_slice(const hps_memory_region *source,
                                          size_t offset, size_t size,
                                          hps_memory_region *out);

HPS_END_DECLS

#endif /* HPS_MEMORY_REGION_H */
