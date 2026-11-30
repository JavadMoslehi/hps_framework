#include <hps/cstr/buffer.h>

int main(void)
{
    char text[12] = { '?' };
    const char embedded[3] = { 'X', '\0', 'Y' };
    hps_cstr_buffer_t buffer;
    hps_string_view_t view;
    size_t length;

    if (hps_cstr_buffer_init(&buffer, text, sizeof text) != HPS_CSTR_OK ||
        text[0] != '\0' || text[1] != '\0' /* zero initialized rest */ ||
        hps_cstr_buffer_append(&buffer, "hello", 5U) != HPS_CSTR_OK ||
        buffer.length != 5U || text[5] != '\0' ||
        hps_cstr_buffer_append(&buffer, " world", 6U) != HPS_CSTR_OK ||
        buffer.length != 11U || text[11] != '\0') {
        return 1;
    }
    if (hps_cstr_buffer_erase(&buffer, 5U, 6U) != HPS_CSTR_OK ||
        buffer.length != 5U || text[5] != '\0' ||
        hps_cstr_buffer_erase(&buffer, 1U, 2U) != HPS_CSTR_OK ||
        buffer.length != 3U || text[0] != 'h' || text[1] != 'l' ||
        text[2] != 'o' || text[3] != '\0' ||
        hps_cstr_buffer_view(&buffer, &view) != HPS_CSTR_OK ||
        view.size != 3U || view.data != text) {
        return 2;
    }
    if (hps_cstr_buffer_append(&buffer, embedded, sizeof embedded) !=
        HPS_CSTR_EMBEDDED_NUL || buffer.length != 3U ||
        hps_cstr_buffer_append(&buffer, "123456789", 9U) !=
        HPS_CSTR_NO_SPACE || buffer.length != 3U ||
        hps_cstr_buffer_erase(&buffer, 1U, (size_t)-1) !=
        HPS_CSTR_OUT_OF_RANGE || text[3] != '\0') {
        return 3;
    }
    length = 99U;
    if (hps_cstr_length_bounded(text, sizeof text, &length) != HPS_CSTR_OK ||
        length != 3U ||
        hps_cstr_length_bounded(text, 3U, &length) !=
        HPS_CSTR_NOT_TERMINATED || length != 3U ||
        hps_cstr_length_bounded(NULL, 0U, &length) !=
        HPS_CSTR_INVALID_ARGUMENT) {
        return 4;
    }
    if (hps_cstr_buffer_clear(&buffer) != HPS_CSTR_OK ||
        buffer.length != 0U || text[0] != '\0' ||
        hps_cstr_buffer_append(&buffer, NULL, 0U) != HPS_CSTR_OK ||
        hps_cstr_buffer_init(&buffer, NULL, 0U) !=
        HPS_CSTR_INVALID_ARGUMENT) {
        return 5;
    }
    return 0;
}
