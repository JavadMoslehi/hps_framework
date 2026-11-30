#include <hps/bytes/cursor.h>

int main()
{
    const unsigned char bytes[3] = { 0x01U, 0x80U, 0xFFU };
    hps_byte_view_t source;
    hps_byte_view_t slice;
    hps_byte_cursor_t cursor;
    unsigned char value = 0U;
    size_t remaining = 99U;

    if (hps_byte_view_init(&source, bytes, sizeof bytes) != HPS_BYTE_VIEW_OK ||
        hps_byte_cursor_init(&cursor, &source) != HPS_BYTE_CURSOR_OK) {
        return 1;
    }
    if (hps_byte_cursor_read_u8(&cursor, &value) != HPS_BYTE_CURSOR_OK ||
        value != 0x01U) {
        return 2;
    }
    if (hps_byte_cursor_read_view(&cursor, 2U, &slice) !=
        HPS_BYTE_CURSOR_OK || slice.data != &bytes[1] || slice.size != 2U) {
        return 3;
    }
    if (hps_byte_cursor_remaining(&cursor, &remaining) !=
        HPS_BYTE_CURSOR_OK || remaining != 0U) {
        return 4;
    }
    return 0;
}
