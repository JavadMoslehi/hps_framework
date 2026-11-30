#include <hps/string/view.h>

hps_string_view_status_t hps_string_view_init(
    hps_string_view_t *out, const char *data, size_t size)
{
    if (out == NULL || (data == NULL && size != 0U)) {
        return HPS_STRING_VIEW_INVALID_ARGUMENT;
    }
    out->data = data;
    out->size = size;
    return HPS_STRING_VIEW_OK;
}

hps_string_view_status_t hps_string_view_subview(
    const hps_string_view_t *source, size_t offset, size_t count,
    hps_string_view_t *out)
{
    const char *start;

    if (source == NULL || out == NULL ||
        (source->data == NULL && source->size != 0U)) {
        return HPS_STRING_VIEW_INVALID_ARGUMENT;
    }
    if (offset > source->size || count > source->size - offset) {
        return HPS_STRING_VIEW_OUT_OF_RANGE;
    }
    start = source->data;
    if (start != NULL) {
        start += offset;
    }
    out->data = start;
    out->size = count;
    return HPS_STRING_VIEW_OK;
}
