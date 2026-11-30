#ifndef HPS_BYTES_VIEW_H
#define HPS_BYTES_VIEW_H

/*
 * Borrowed, read-only view of a sequence of bytes.
 * No ownership, allocation, libc calls, or runtime initialization.
 * The caller guarantees that the described bytes remain accessible.
 */

#include <hps/base/types.h>

HPS_BEGIN_DECLS

typedef struct hps_byte_view_s {
    const unsigned char *data;
    size_t size;
} hps_byte_view_t;

typedef enum hps_byte_view_status_e {
    HPS_BYTE_VIEW_OK = 0,
    HPS_BYTE_VIEW_INVALID_ARGUMENT = 1,
    HPS_BYTE_VIEW_OUT_OF_RANGE = 2
} hps_byte_view_status_t;

/* NULL data is valid only when size is zero. On failure, *out is unchanged. */
hps_byte_view_status_t hps_byte_view_init(hps_byte_view_t *out,
                                          const void *data, size_t size);

/*
 * Select [offset, offset + size), with overflow-safe bounds checks.
 * A zero-length subview at the end is valid. source == out is supported.
 * On failure, *out remains unchanged. No pointer arithmetic on NULL.
 */
hps_byte_view_status_t hps_byte_view_subview(
    const hps_byte_view_t *source, size_t offset, size_t size,
    hps_byte_view_t *out);

/* Read one byte at index. On failure, *out_value remains unchanged. */
hps_byte_view_status_t hps_byte_view_at(const hps_byte_view_t *source,
                                        size_t index, unsigned char *out_value);

HPS_END_DECLS

#endif /* HPS_BYTES_VIEW_H */
