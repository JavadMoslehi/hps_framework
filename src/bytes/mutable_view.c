#include <hps/bytes/mutable_view.h>

hps_byte_view_status_t hps_mutable_byte_view_init(
    hps_mutable_byte_view_t *out, void *data, size_t size)
{
    if (out == NULL || (data == NULL && size != 0U)) {
        return HPS_BYTE_VIEW_INVALID_ARGUMENT;
    }

    out->data = (unsigned char *)data;
    out->size = size;
    return HPS_BYTE_VIEW_OK;
}

hps_byte_view_status_t hps_mutable_byte_view_subview(
    const hps_mutable_byte_view_t *source, size_t offset, size_t size,
    hps_mutable_byte_view_t *out)
{
    unsigned char *start;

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

hps_byte_view_status_t hps_mutable_byte_view_set(
    const hps_mutable_byte_view_t *view, size_t index, unsigned char value)
{
    if (view == NULL || (view->data == NULL && view->size != 0U)) {
        return HPS_BYTE_VIEW_INVALID_ARGUMENT;
    }
    if (index >= view->size) {
        return HPS_BYTE_VIEW_OUT_OF_RANGE;
    }

    view->data[index] = value;
    return HPS_BYTE_VIEW_OK;
}

hps_byte_view_status_t hps_mutable_byte_view_to_read_only(
    const hps_mutable_byte_view_t *source, hps_byte_view_t *out)
{
    if (source == NULL || out == NULL ||
        (source->data == NULL && source->size != 0U)) {
        return HPS_BYTE_VIEW_INVALID_ARGUMENT;
    }

    out->data = source->data;
    out->size = source->size;
    return HPS_BYTE_VIEW_OK;
}
