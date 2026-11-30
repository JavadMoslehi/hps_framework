#include <hps/bytes/view.h>

hps_byte_view_status_t hps_byte_view_init(hps_byte_view_t *out,
                                          const void *data, size_t size)
{
    if (out == NULL || (data == NULL && size != 0U)) {
        return HPS_BYTE_VIEW_INVALID_ARGUMENT;
    }

    out->data = (const unsigned char *)data;
    out->size = size;
    return HPS_BYTE_VIEW_OK;
}

hps_byte_view_status_t hps_byte_view_subview(
    const hps_byte_view_t *source, size_t offset, size_t size,
    hps_byte_view_t *out)
{
    const unsigned char *start;

    if (source == NULL || out == NULL ||
        (source->data == NULL && source->size != 0U)) {
        return HPS_BYTE_VIEW_INVALID_ARGUMENT;
    }
    if (offset > source->size || size > source->size - offset) {
        return HPS_BYTE_VIEW_OUT_OF_RANGE;
    }

    start = source->data;
    if (start != NULL) {
        start += offset;
    }

    out->data = start;
    out->size = size;
    return HPS_BYTE_VIEW_OK;
}

hps_byte_view_status_t hps_byte_view_at(const hps_byte_view_t *source,
                                        size_t index, unsigned char *out_value)
{
    if (source == NULL || out_value == NULL ||
        (source->data == NULL && source->size != 0U)) {
        return HPS_BYTE_VIEW_INVALID_ARGUMENT;
    }
    if (index >= source->size) {
        return HPS_BYTE_VIEW_OUT_OF_RANGE;
    }

    *out_value = source->data[index];
    return HPS_BYTE_VIEW_OK;
}
