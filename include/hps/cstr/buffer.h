#ifndef HPS_CSTR_BUFFER_H
#define HPS_CSTR_BUFFER_H

/* Borrowed, NUL-terminated character buffer. Not an owning string.
 * Invariant: data != NULL, capacity >= 1, length < capacity,
 * data[length] == '\0', and data[0..length) contains no NUL byte.
 * Caller retains ownership; modifications must go through the API while
 * this descriptor is in use, and aliases must respect the same invariant.
 */

#include <hps/string/view.h>

HPS_BEGIN_DECLS

typedef struct hps_cstr_buffer_s {
    char *data;
    size_t length;
    size_t capacity;
} hps_cstr_buffer_t;

typedef enum hps_cstr_status_e {
    HPS_CSTR_OK = 0,
    HPS_CSTR_INVALID_ARGUMENT = 1,
    HPS_CSTR_OUT_OF_RANGE = 2,
    HPS_CSTR_NO_SPACE = 3,
    HPS_CSTR_NOT_TERMINATED = 4,
    HPS_CSTR_EMBEDDED_NUL = 5
} hps_cstr_status_t;

/* Initializes the buffer with an empty NUL-terminated string; writes one
 * byte ('\0'), without clearing the rest of the caller's storage.
 */
hps_cstr_status_t hps_cstr_buffer_init(
    hps_cstr_buffer_t *out, char *storage, size_t capacity);

/* Scan at most limit readable chars. Unchanged output on failure.
 * No implicit unbounded strlen, even when the source is malformed.
 */
hps_cstr_status_t hps_cstr_length_bounded(
    const char *data, size_t limit, size_t *out_length);

/* Appends exactly count non-NUL chars, then writes the final terminator.
 * Source must be valid for count chars, and must not overlap destination
 * storage. No partial append when capacity or input validation fails.
 */
hps_cstr_status_t hps_cstr_buffer_append(
    hps_cstr_buffer_t *buffer, const char *source, size_t count);

/* Removes [index, index+count), including proper movement of the final NUL.
 * This calls the same generic overlapping move as hps_byte_buffer_erase.
 */
hps_cstr_status_t hps_cstr_buffer_erase(
    hps_cstr_buffer_t *buffer, size_t index, size_t count);

hps_cstr_status_t hps_cstr_buffer_clear(hps_cstr_buffer_t *buffer);

/* Borrows the content without its NUL terminator; no byte copying. */
hps_cstr_status_t hps_cstr_buffer_view(
    const hps_cstr_buffer_t *buffer, hps_string_view_t *out);

HPS_END_DECLS

#endif /* HPS_CSTR_BUFFER_H */
