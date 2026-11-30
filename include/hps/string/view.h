#ifndef HPS_STRING_VIEW_H
#define HPS_STRING_VIEW_H

/* Read-only, borrowed sequence of char values (no implied NUL byte).
 * This is a code-unit view: no UTF-8 validation or ownership is implied.
 */

#include <hps/base/types.h>

HPS_BEGIN_DECLS

typedef struct hps_string_view_s {
    const char *data;
    size_t size;
} hps_string_view_t;

typedef enum hps_string_view_status_e {
    HPS_STRING_VIEW_OK = 0,
    HPS_STRING_VIEW_INVALID_ARGUMENT = 1,
    HPS_STRING_VIEW_OUT_OF_RANGE = 2
} hps_string_view_status_t;

hps_string_view_status_t hps_string_view_init(
    hps_string_view_t *out, const char *data, size_t size);

hps_string_view_status_t hps_string_view_subview(
    const hps_string_view_t *source, size_t offset, size_t count,
    hps_string_view_t *out);

HPS_END_DECLS

#endif /* HPS_STRING_VIEW_H */
