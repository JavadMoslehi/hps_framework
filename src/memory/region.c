#include <hps/memory/region.h>

hps_memory_status hps_memory_region_init(hps_memory_region *out,
                                         void *storage, size_t size) {
    if (out == NULL || (storage == NULL && size != 0U)) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }
    out->data = (unsigned char *)storage;
    out->size = size;
    return HPS_MEMORY_OK;
}

hps_memory_status hps_memory_region_slice(const hps_memory_region *source,
                                          size_t offset, size_t size,
                                          hps_memory_region *out){
    unsigned char *start;
    if (source == NULL || out == NULL) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }

    if (source->data == NULL && source->size != 0U) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }

    if (offset > source->size || size > source->size - offset) {
        return HPS_MEMORY_OUT_OF_RANGE;
    }

    /* Never perform pointer arithmetic on NULL, even for a zero offset. */
    start = source->data;
    if (start != NULL) {
        start += offset;
    }

    out->data = start;
    out->size = size;
    return HPS_MEMORY_OK;
}
