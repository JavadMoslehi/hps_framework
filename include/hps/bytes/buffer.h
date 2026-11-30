#ifndef HPS_BYTES_BUFFER_H
#define HPS_BYTES_BUFFER_H

/* Borrowed, resizable-in-place sequence of bytes.
 * data is caller-owned; no heap or implicit realloc ever occurs.
 * The initialized prefix is [0, length), and length <= capacity.
 * A copy of this descriptor is another alias to the SAME storage, not an
 * independently owned buffer. Do not mistake it for an owning vector.
 */

#include <hps/bytes/view.h>

HPS_BEGIN_DECLS

typedef struct hps_byte_buffer_s {
    unsigned char *data;
    size_t length;
    size_t capacity;
} hps_byte_buffer_t;

typedef enum hps_byte_buffer_status_e {
    HPS_BYTE_BUFFER_OK = 0,
    HPS_BYTE_BUFFER_INVALID_ARGUMENT = 1,
    HPS_BYTE_BUFFER_OUT_OF_RANGE = 2,
    HPS_BYTE_BUFFER_NO_SPACE = 3
} hps_byte_buffer_status_t;

/* Initializes an empty buffer; existing storage bytes are NOT cleared.
 * NULL data is permitted only for zero capacity.
 */
hps_byte_buffer_status_t hps_byte_buffer_init(
    hps_byte_buffer_t *out, void *storage, size_t capacity);

/* Attach a pre-populated prefix; length must not exceed capacity. */
hps_byte_buffer_status_t hps_byte_buffer_attach(
    hps_byte_buffer_t *out, void *storage, size_t length, size_t capacity);

/* Drops the logical contents without erasing sensitive storage. */
hps_byte_buffer_status_t hps_byte_buffer_clear(hps_byte_buffer_t *buffer);

/* No truncation on failure; no source/destination overlap is permitted.
 * A nonzero source must be valid for count bytes and disjoint from the
 * entire writable storage region. For zero count, source may be NULL.
 */
hps_byte_buffer_status_t hps_byte_buffer_append(
    hps_byte_buffer_t *buffer, const void *source, size_t count);

hps_byte_buffer_status_t hps_byte_buffer_append_byte(
    hps_byte_buffer_t *buffer, unsigned char value);

/* Inserts before index. Caller must supply a non-overlapping source.
 * Existing bytes shift right using the common Memory move primitive.
 */
hps_byte_buffer_status_t hps_byte_buffer_insert(
    hps_byte_buffer_t *buffer, size_t index, const void *source,
    size_t count);

/* Removes [index, index + count); trailing storage is not zeroized. */
hps_byte_buffer_status_t hps_byte_buffer_erase(
    hps_byte_buffer_t *buffer, size_t index, size_t count);

/* Borrow the initialized prefix as a read-only view (no byte copy).
 * On error, *out is unchanged. The view is invalidated when source storage
 * expires; subsequent buffer writes can change what the view observes.
 */
hps_byte_buffer_status_t hps_byte_buffer_view(
    const hps_byte_buffer_t *buffer, hps_byte_view_t *out);

HPS_END_DECLS

#endif /* HPS_BYTES_BUFFER_H */
