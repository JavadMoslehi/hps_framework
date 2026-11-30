#include <hps/bytes/buffer.h>
#include <hps/memory/operations.h>

static int hps_byte_buffer_is_valid(const hps_byte_buffer_t *buffer)
{
    return buffer != NULL && buffer->length <= buffer->capacity &&
           (buffer->data != NULL || buffer->capacity == 0U);
}

hps_byte_buffer_status_t hps_byte_buffer_attach(
    hps_byte_buffer_t *out, void *storage, size_t length, size_t capacity)
{
    if (out == NULL || length > capacity ||
        (storage == NULL && capacity != 0U)) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    out->data = (unsigned char *)storage;
    out->length = length;
    out->capacity = capacity;
    return HPS_BYTE_BUFFER_OK;
}

hps_byte_buffer_status_t hps_byte_buffer_init(
    hps_byte_buffer_t *out, void *storage, size_t capacity)
{
    return hps_byte_buffer_attach(out, storage, 0U, capacity);
}

hps_byte_buffer_status_t hps_byte_buffer_clear(hps_byte_buffer_t *buffer)
{
    if (!hps_byte_buffer_is_valid(buffer)) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    buffer->length = 0U;
    return HPS_BYTE_BUFFER_OK;
}

hps_byte_buffer_status_t hps_byte_buffer_append(
    hps_byte_buffer_t *buffer, const void *source, size_t count)
{
    if (!hps_byte_buffer_is_valid(buffer) ||
        (count != 0U && source == NULL)) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    if (count > buffer->capacity - buffer->length) {
        return HPS_BYTE_BUFFER_NO_SPACE;
    }
    if (count != 0U) {
        (void)hps_memory_copy(buffer->data + buffer->length, source, count);
        buffer->length += count;
    }
    return HPS_BYTE_BUFFER_OK;
}

hps_byte_buffer_status_t hps_byte_buffer_append_byte(
    hps_byte_buffer_t *buffer, unsigned char value)
{
    if (!hps_byte_buffer_is_valid(buffer)) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    if (buffer->length == buffer->capacity) {
        return HPS_BYTE_BUFFER_NO_SPACE;
    }
    buffer->data[buffer->length] = value;
    ++buffer->length;
    return HPS_BYTE_BUFFER_OK;
}

hps_byte_buffer_status_t hps_byte_buffer_insert(
    hps_byte_buffer_t *buffer, size_t index, const void *source,
    size_t count)
{
    if (!hps_byte_buffer_is_valid(buffer) ||
        (count != 0U && source == NULL)) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    if (index > buffer->length) {
        return HPS_BYTE_BUFFER_OUT_OF_RANGE;
    }
    if (count > buffer->capacity - buffer->length) {
        return HPS_BYTE_BUFFER_NO_SPACE;
    }
    if (count != 0U) {
        (void)hps_memory_move_within(buffer->data, buffer->capacity,
                                     index + count, index,
                                     buffer->length - index);
        (void)hps_memory_copy(buffer->data + index, source, count);
        buffer->length += count;
    }
    return HPS_BYTE_BUFFER_OK;
}

hps_byte_buffer_status_t hps_byte_buffer_erase(
    hps_byte_buffer_t *buffer, size_t index, size_t count)
{
    if (!hps_byte_buffer_is_valid(buffer)) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    if (index > buffer->length || count > buffer->length - index) {
        return HPS_BYTE_BUFFER_OUT_OF_RANGE;
    }
    if (count != 0U) {
        (void)hps_memory_move_within(buffer->data, buffer->capacity,
                                     index, index + count,
                                     buffer->length - index - count);
        buffer->length -= count;
    }
    return HPS_BYTE_BUFFER_OK;
}

hps_byte_buffer_status_t hps_byte_buffer_view(
    const hps_byte_buffer_t *buffer, hps_byte_view_t *out)
{
    if (!hps_byte_buffer_is_valid(buffer) || out == NULL) {
        return HPS_BYTE_BUFFER_INVALID_ARGUMENT;
    }
    out->data = buffer->data;
    out->size = buffer->length;
    return HPS_BYTE_BUFFER_OK;
}
