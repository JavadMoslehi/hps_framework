#ifndef HPS_BYTES_CURSOR_H
#define HPS_BYTES_CURSOR_H

/*
 * Sequential, read-only cursor over borrowed bytes.
 * The caller retains ownership and guarantees the source buffer lifetime.
 * No heap allocation, libc, I/O, blocking or mutable global state.
 */

#include <hps/bytes/view.h>

HPS_BEGIN_DECLS

typedef struct hps_byte_cursor_s {
    hps_byte_view_t source;
    size_t position;
} hps_byte_cursor_t;

typedef enum hps_byte_cursor_status_e {
    HPS_BYTE_CURSOR_OK = 0,
    HPS_BYTE_CURSOR_INVALID_ARGUMENT = 1,
    HPS_BYTE_CURSOR_INSUFFICIENT_DATA = 2
} hps_byte_cursor_status_t;

/*
 * Copies the source view (not its bytes) and resets the position to zero.
 * NULL data is valid only with zero length. On failure, *out is unchanged.
 */
hps_byte_cursor_status_t hps_byte_cursor_init(
    hps_byte_cursor_t *out, const hps_byte_view_t *source);

/*
 * Returns the number of unread bytes without advancing the cursor.
 * The output must not alias cursor metadata. Unchanged on failure.
 */
hps_byte_cursor_status_t hps_byte_cursor_remaining(
    const hps_byte_cursor_t *cursor, size_t *out_remaining);

/*
 * Reads one byte and advances by one. On failure, neither the position
 * nor *out_value changes. Output storage must not overlap cursor metadata.
 */
hps_byte_cursor_status_t hps_byte_cursor_read_u8(
    hps_byte_cursor_t *cursor, unsigned char *out_value);

/*
 * Borrows the next count bytes as a read-only view and advances by count.
 * count == 0 is permitted at the end. On failure, state and output are
 * unchanged; out must not point to cursor->source.
 */
hps_byte_cursor_status_t hps_byte_cursor_read_view(
    hps_byte_cursor_t *cursor, size_t count, hps_byte_view_t *out);

/* Advances without reading. On failure, position remains unchanged. */
hps_byte_cursor_status_t hps_byte_cursor_skip(
    hps_byte_cursor_t *cursor, size_t count);

HPS_END_DECLS

#endif /* HPS_BYTES_CURSOR_H */
