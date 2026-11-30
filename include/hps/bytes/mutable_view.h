#ifndef HPS_BYTES_MUTABLE_VIEW_H
#define HPS_BYTES_MUTABLE_VIEW_H

/*
 * Borrowed, writable byte view. Ownership stays with the caller.
 * The storage must be writable and must outlive every use of the view.
 * No heap allocation, libc, OS service, or implicit synchronization.
 */

#include <hps/bytes/view.h>

HPS_BEGIN_DECLS

typedef struct hps_mutable_byte_view_s {
    unsigned char *data;
    size_t size;
} hps_mutable_byte_view_t;

/* NULL data is valid only for size zero. On failure, *out is unchanged. */
hps_byte_view_status_t hps_mutable_byte_view_init(
    hps_mutable_byte_view_t *out, void *data, size_t size);

/*
 * Returns a borrowed, writable slice. The end position with length zero
 * is valid. source == out is supported. On failure, *out is unchanged.
 */
hps_byte_view_status_t hps_mutable_byte_view_subview(
    const hps_mutable_byte_view_t *source, size_t offset, size_t size,
    hps_mutable_byte_view_t *out);

/* Write exactly one byte. On failure, the underlying bytes are unchanged. */
hps_byte_view_status_t hps_mutable_byte_view_set(
    const hps_mutable_byte_view_t *view, size_t index, unsigned char value);

/*
 * Create a read-only alias. This does not freeze the underlying storage:
 * other writable aliases remain usable. On failure, *out is unchanged.
 */
hps_byte_view_status_t hps_mutable_byte_view_to_read_only(
    const hps_mutable_byte_view_t *source, hps_byte_view_t *out);

HPS_END_DECLS

#endif /* HPS_BYTES_MUTABLE_VIEW_H */
