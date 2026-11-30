#include <hps/memory/operations.h>
#include <hps/bytes/buffer.h>
#include <hps/string/view.h>
#include <hps/cstr/buffer.h>
#include <hps/codec/hex.h>

int main()
{
    unsigned char storage[4] = { 0U, 0U, 0U, 0U };
    hps_byte_buffer_t bytes;
    char text[9];
    hps_cstr_buffer_t cstr;
    hps_byte_view_t view;
    size_t written;

    if (hps_byte_buffer_init(&bytes, storage, sizeof storage) !=
        HPS_BYTE_BUFFER_OK ||
        hps_byte_buffer_append_byte(&bytes, 0xABU) != HPS_BYTE_BUFFER_OK ||
        hps_byte_buffer_view(&bytes, &view) != HPS_BYTE_BUFFER_OK ||
        hps_hex_encode(&view, text, sizeof text, &written) != HPS_HEX_OK ||
        written != 2U || text[0] != 'A' || text[1] != 'B') {
        return 1;
    }
    if (hps_cstr_buffer_init(&cstr, text, sizeof text) != HPS_CSTR_OK ||
        hps_cstr_buffer_append(&cstr, "hello", 5U) != HPS_CSTR_OK ||
        hps_cstr_buffer_erase(&cstr, 1U, 3U) != HPS_CSTR_OK ||
        cstr.length != 2U || text[0] != 'h' || text[1] != 'o' ||
        text[2] != '\0') {
        return 2;
    }
    return 0;
}
