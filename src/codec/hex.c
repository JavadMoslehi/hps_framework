#include <hps/codec/hex.h>
#include <limits.h>

#if CHAR_BIT == 8
static int hps_hex_digit_value(char digit)
{
    if (digit >= '0' && digit <= '9') {
        return digit - '0';
    }
    switch (digit) {
        case 'a': case 'A': return 10;
        case 'b': case 'B': return 11;
        case 'c': case 'C': return 12;
        case 'd': case 'D': return 13;
        case 'e': case 'E': return 14;
        case 'f': case 'F': return 15;
        default: return -1;
    }
}
#endif

hps_hex_status_t hps_hex_encode(
    const hps_byte_view_t *source, char *destination, size_t capacity,
    size_t *out_length)
{
#if CHAR_BIT == 8
    static const char digits[] = "0123456789ABCDEF";
    size_t i;

    if (source == NULL || out_length == NULL || destination == NULL ||
        (source->data == NULL && source->size != 0U)) {
        return HPS_HEX_INVALID_ARGUMENT;
    }
    if (capacity == 0U || source->size > (capacity - 1U) / 2U) {
        return HPS_HEX_NO_SPACE;
    }
    for (i = 0U; i < source->size; ++i) {
        unsigned char value;

        value = source->data[i];
        destination[2U * i] = digits[(size_t)(value >> 4)];
        destination[2U * i + 1U] = digits[(size_t)(value & 15U)];
    }
    destination[2U * source->size] = '\0';
    *out_length = 2U * source->size;
    return HPS_HEX_OK;
#else
    (void)source;
    (void)destination;
    (void)capacity;
    (void)out_length;
    return HPS_HEX_UNSUPPORTED_BYTE_WIDTH;
#endif
}

hps_hex_status_t hps_hex_decode(
    const char *source, size_t length, unsigned char *destination,
    size_t capacity, size_t *out_length)
{
#if CHAR_BIT == 8
    size_t i;

    if (out_length == NULL || (source == NULL && length != 0U) ||
        (destination == NULL && length != 0U)) {
        return HPS_HEX_INVALID_ARGUMENT;
    }
    if (length % 2U != 0U) {
        return HPS_HEX_INVALID_LENGTH;
    }
    if (length / 2U > capacity) {
        return HPS_HEX_NO_SPACE;
    }
    /* Validate the whole input before mutating any output. */
    for (i = 0U; i < length; ++i) {
        if (hps_hex_digit_value(source[i]) < 0) {
            return HPS_HEX_INVALID_CHARACTER;
        }
    }
    for (i = 0U; i < length / 2U; ++i) {
        int high;
        int low;

        high = hps_hex_digit_value(source[i * 2U]);
        low = hps_hex_digit_value(source[i * 2U + 1U]);
        destination[i] = (unsigned char)((high << 4) | low);
    }
    *out_length = length / 2U;
    return HPS_HEX_OK;
#else
    (void)source;
    (void)length;
    (void)destination;
    (void)capacity;
    (void)out_length;
    return HPS_HEX_UNSUPPORTED_BYTE_WIDTH;
#endif
}
