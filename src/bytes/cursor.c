#include <hps/bytes/cursor.h>

static int hps_byte_cursor_is_valid(const hps_byte_cursor_t *cursor)
{
    return cursor != NULL &&
           !(cursor->source.data == NULL && cursor->source.size != 0U) &&
           cursor->position <= cursor->source.size;
}

hps_byte_cursor_status_t hps_byte_cursor_init(
    hps_byte_cursor_t *out, const hps_byte_view_t *source)
{
    if (out == NULL || source == NULL ||
        (source->data == NULL && source->size != 0U)) {
        return HPS_BYTE_CURSOR_INVALID_ARGUMENT;
    }

    out->source = *source;
    out->position = 0U;
    return HPS_BYTE_CURSOR_OK;
}

hps_byte_cursor_status_t hps_byte_cursor_remaining(
    const hps_byte_cursor_t *cursor, size_t *out_remaining)
{
    if (!hps_byte_cursor_is_valid(cursor) || out_remaining == NULL ||
        out_remaining == &cursor->position ||
        out_remaining == &cursor->source.size) {
        return HPS_BYTE_CURSOR_INVALID_ARGUMENT;
    }

    *out_remaining = cursor->source.size - cursor->position;
    return HPS_BYTE_CURSOR_OK;
}

hps_byte_cursor_status_t hps_byte_cursor_read_u8(
    hps_byte_cursor_t *cursor, unsigned char *out_value)
{
    if (!hps_byte_cursor_is_valid(cursor) || out_value == NULL) {
        return HPS_BYTE_CURSOR_INVALID_ARGUMENT;
    }
    if (cursor->position == cursor->source.size) {
        return HPS_BYTE_CURSOR_INSUFFICIENT_DATA;
    }

    *out_value = cursor->source.data[cursor->position];
    ++cursor->position;
    return HPS_BYTE_CURSOR_OK;
}

hps_byte_cursor_status_t hps_byte_cursor_read_view(
    hps_byte_cursor_t *cursor, size_t count, hps_byte_view_t *out)
{
    const unsigned char *start;

    if (!hps_byte_cursor_is_valid(cursor) || out == NULL ||
        out == &cursor->source) {
        return HPS_BYTE_CURSOR_INVALID_ARGUMENT;
    }
    if (count > cursor->source.size - cursor->position) {
        return HPS_BYTE_CURSOR_INSUFFICIENT_DATA;
    }

    start = cursor->source.data;
    if (start != NULL) {
        start += cursor->position;
    }

    out->data = start;
    out->size = count;
    cursor->position += count;
    return HPS_BYTE_CURSOR_OK;
}

hps_byte_cursor_status_t hps_byte_cursor_skip(
    hps_byte_cursor_t *cursor, size_t count)
{
    if (!hps_byte_cursor_is_valid(cursor)) {
        return HPS_BYTE_CURSOR_INVALID_ARGUMENT;
    }
    if (count > cursor->source.size - cursor->position) {
        return HPS_BYTE_CURSOR_INSUFFICIENT_DATA;
    }

    cursor->position += count;
    return HPS_BYTE_CURSOR_OK;
}
