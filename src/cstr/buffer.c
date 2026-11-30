#include <hps/cstr/buffer.h>
#include <hps/memory/operations.h>

static int hps_cstr_buffer_is_valid(const hps_cstr_buffer_t *buffer)
{
    return buffer != NULL && buffer->data != NULL &&
           buffer->capacity != 0U && buffer->length < buffer->capacity &&
           buffer->data[buffer->length] == '\0';
}

hps_cstr_status_t hps_cstr_buffer_init(
    hps_cstr_buffer_t *out, char *storage, size_t capacity)
{
    if (out == NULL || storage == NULL || capacity == 0U) {
        return HPS_CSTR_INVALID_ARGUMENT;
    }
    storage[0] = '\0';
    out->data = storage;
    out->length = 0U;
    out->capacity = capacity;
    return HPS_CSTR_OK;
}

hps_cstr_status_t hps_cstr_length_bounded(
    const char *data, size_t limit, size_t *out_length)
{
    size_t i;

    if (data == NULL || out_length == NULL) {
        return HPS_CSTR_INVALID_ARGUMENT;
    }
    for (i = 0U; i < limit; ++i) {
        if (data[i] == '\0') {
            *out_length = i;
            return HPS_CSTR_OK;
        }
    }
    return HPS_CSTR_NOT_TERMINATED;
}

hps_cstr_status_t hps_cstr_buffer_append(
    hps_cstr_buffer_t *buffer, const char *source, size_t count)
{
    size_t i;

    if (!hps_cstr_buffer_is_valid(buffer) ||
        (count != 0U && source == NULL)) {
        return HPS_CSTR_INVALID_ARGUMENT;
    }
    if (count > (buffer->capacity - 1U) - buffer->length) {
        return HPS_CSTR_NO_SPACE;
    }
    for (i = 0U; i < count; ++i) {
        if (source[i] == '\0') {
            return HPS_CSTR_EMBEDDED_NUL;
        }
    }
    if (count != 0U) {
        (void)hps_memory_copy(buffer->data + buffer->length, source, count);
        buffer->length += count;
        buffer->data[buffer->length] = '\0';
    }
    return HPS_CSTR_OK;
}

hps_cstr_status_t hps_cstr_buffer_erase(
    hps_cstr_buffer_t *buffer, size_t index, size_t count)
{
    if (!hps_cstr_buffer_is_valid(buffer)) {
        return HPS_CSTR_INVALID_ARGUMENT;
    }
    if (index > buffer->length || count > buffer->length - index) {
        return HPS_CSTR_OUT_OF_RANGE;
    }
    if (count != 0U) {
        (void)hps_memory_move_within(buffer->data, buffer->capacity,
                                     index, index + count,
                                     buffer->length - index - count + 1U);
        buffer->length -= count;
    }
    return HPS_CSTR_OK;
}

hps_cstr_status_t hps_cstr_buffer_clear(hps_cstr_buffer_t *buffer)
{
    if (!hps_cstr_buffer_is_valid(buffer)) {
        return HPS_CSTR_INVALID_ARGUMENT;
    }
    buffer->data[0] = '\0';
    buffer->length = 0U;
    return HPS_CSTR_OK;
}

hps_cstr_status_t hps_cstr_buffer_view(
    const hps_cstr_buffer_t *buffer, hps_string_view_t *out)
{
    if (!hps_cstr_buffer_is_valid(buffer) || out == NULL) {
        return HPS_CSTR_INVALID_ARGUMENT;
    }
    out->data = buffer->data;
    out->size = buffer->length;
    return HPS_CSTR_OK;
}
