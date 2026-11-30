#include <hps/memory/operations.h>

hps_memory_status_t hps_memory_copy(void *destination, const void *source,
                                    size_t count)
{
    unsigned char *dst;
    const unsigned char *src;
    size_t i;

    if (count != 0U && (destination == NULL || source == NULL)) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }
    dst = (unsigned char *)destination;
    src = (const unsigned char *)source;
    for (i = 0U; i < count; ++i) {
        dst[i] = src[i];
    }
    return HPS_MEMORY_OK;
}

hps_memory_status_t hps_memory_fill(void *destination, unsigned char value,
                                    size_t count)
{
    unsigned char *dst;
    size_t i;

    if (count != 0U && destination == NULL) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }
    dst = (unsigned char *)destination;
    for (i = 0U; i < count; ++i) {
        dst[i] = value;
    }
    return HPS_MEMORY_OK;
}

hps_memory_status_t hps_memory_compare(const void *left, const void *right,
                                       size_t count, int *out_order)
{
    const unsigned char *lhs;
    const unsigned char *rhs;
    size_t i;
    int order;

    if (out_order == NULL || (count != 0U &&
        (left == NULL || right == NULL))) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }
    lhs = (const unsigned char *)left;
    rhs = (const unsigned char *)right;
    order = 0;
    for (i = 0U; i < count; ++i) {
        if (lhs[i] < rhs[i]) {
            order = -1;
            break;
        }
        if (lhs[i] > rhs[i]) {
            order = 1;
            break;
        }
    }
    *out_order = order;
    return HPS_MEMORY_OK;
}

hps_memory_status_t hps_memory_move_within(void *storage, size_t capacity,
                                           size_t destination_offset,
                                           size_t source_offset, size_t count)
{
    unsigned char *bytes;
    size_t i;

    if ((storage == NULL && capacity != 0U) ||
        (storage == NULL && count != 0U)) {
        return HPS_MEMORY_INVALID_ARGUMENT;
    }
    if (destination_offset > capacity || source_offset > capacity ||
        count > capacity - destination_offset ||
        count > capacity - source_offset) {
        return HPS_MEMORY_OUT_OF_RANGE;
    }
    if (count == 0U || destination_offset == source_offset) {
        return HPS_MEMORY_OK;
    }

    bytes = (unsigned char *)storage;
    if (destination_offset < source_offset) {
        for (i = 0U; i < count; ++i) {
            bytes[destination_offset + i] = bytes[source_offset + i];
        }
    } else {
        for (i = count; i != 0U; --i) {
            bytes[destination_offset + (i - 1U)] =
                bytes[source_offset + (i - 1U)];
        }
    }
    return HPS_MEMORY_OK;
}
