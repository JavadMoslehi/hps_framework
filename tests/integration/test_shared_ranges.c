#include <hps/bytes/buffer.h>
#include <hps/cstr/buffer.h>

/* Both byte arrays and NUL-terminated strings reuse Memory's bounded
 * overlap-safe movement, but retain their distinct content invariants.
 */
int main(void)
{
    unsigned char raw[10];
    char text[10];
    hps_byte_buffer_t bytes;
    hps_cstr_buffer_t string;
    size_t i;

    if (hps_byte_buffer_init(&bytes, raw, sizeof raw) != HPS_BYTE_BUFFER_OK ||
        hps_cstr_buffer_init(&string, text, sizeof text) != HPS_CSTR_OK ||
        hps_byte_buffer_append(&bytes, "abcdef", 6U) != HPS_BYTE_BUFFER_OK ||
        hps_cstr_buffer_append(&string, "abcdef", 6U) != HPS_CSTR_OK ||
        hps_byte_buffer_erase(&bytes, 2U, 3U) != HPS_BYTE_BUFFER_OK ||
        hps_cstr_buffer_erase(&string, 2U, 3U) != HPS_CSTR_OK ||
        bytes.length != 3U || string.length != 3U || text[3] != '\0') {
        return 1;
    }
    for (i = 0U; i < bytes.length; ++i) {
        if (raw[i] != (unsigned char)text[i]) {
            return 2;
        }
    }
    if (hps_byte_buffer_append_byte(&bytes, 0U) != HPS_BYTE_BUFFER_OK ||
        bytes.length != 4U || raw[3] != 0U ||
        hps_cstr_buffer_append(&string, "\0", 1U) !=
        HPS_CSTR_EMBEDDED_NUL || string.length != 3U) {
        return 3;
    }
    return 0;
}
