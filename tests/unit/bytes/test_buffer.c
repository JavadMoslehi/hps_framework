#include <hps/bytes/buffer.h>

int main(void)
{
    unsigned char storage[8] = { 99U, 99U, 99U, 99U, 99U, 99U, 99U, 99U };
    unsigned char bytes[3] = { 10U, 20U, 30U };
    hps_byte_buffer_t buffer;
    hps_byte_buffer_t saved;
    hps_byte_view_t view;

    if (hps_byte_buffer_init(&buffer, storage, sizeof storage) !=
        HPS_BYTE_BUFFER_OK || buffer.length != 0U || storage[0] != 99U ||
        hps_byte_buffer_append(&buffer, bytes, sizeof bytes) !=
        HPS_BYTE_BUFFER_OK || buffer.length != 3U || storage[2] != 30U ||
        hps_byte_buffer_append_byte(&buffer, 40U) != HPS_BYTE_BUFFER_OK ||
        storage[3] != 40U) {
        return 1;
    }
    if (hps_byte_buffer_insert(&buffer, 1U, bytes, 2U) !=
        HPS_BYTE_BUFFER_OK || buffer.length != 6U ||
        storage[0] != 10U || storage[1] != 10U || storage[2] != 20U ||
        storage[3] != 20U || storage[4] != 30U || storage[5] != 40U) {
        return 2;
    }
    if (hps_byte_buffer_erase(&buffer, 1U, 3U) != HPS_BYTE_BUFFER_OK ||
        buffer.length != 3U || storage[0] != 10U ||
        storage[1] != 30U || storage[2] != 40U ||
        hps_byte_buffer_view(&buffer, &view) != HPS_BYTE_BUFFER_OK ||
        view.data != storage || view.size != 3U) {
        return 3;
    }
    saved = buffer;
    if (hps_byte_buffer_insert(&buffer, 4U, bytes, 1U) !=
        HPS_BYTE_BUFFER_OUT_OF_RANGE ||
        hps_byte_buffer_erase(&buffer, 1U, (size_t)-1) !=
        HPS_BYTE_BUFFER_OUT_OF_RANGE ||
        hps_byte_buffer_append(&buffer, bytes, 6U) !=
        HPS_BYTE_BUFFER_NO_SPACE || buffer.length != saved.length ||
        storage[0] != 10U || storage[2] != 40U) {
        return 4;
    }
    if (hps_byte_buffer_clear(&buffer) != HPS_BYTE_BUFFER_OK ||
        buffer.length != 0U || storage[0] != 10U ||
        hps_byte_buffer_append(&buffer, NULL, 0U) != HPS_BYTE_BUFFER_OK ||
        hps_byte_buffer_append(&buffer, NULL, 1U) !=
        HPS_BYTE_BUFFER_INVALID_ARGUMENT) {
        return 5;
    }
    if (hps_byte_buffer_attach(&buffer, storage, 9U, sizeof storage) !=
        HPS_BYTE_BUFFER_INVALID_ARGUMENT || buffer.length != 0U ||
        hps_byte_buffer_init(&buffer, NULL, 0U) != HPS_BYTE_BUFFER_OK ||
        hps_byte_buffer_append(&buffer, NULL, 0U) != HPS_BYTE_BUFFER_OK ||
        hps_byte_buffer_append_byte(&buffer, 1U) != HPS_BYTE_BUFFER_NO_SPACE ||
        hps_byte_buffer_erase(&buffer, 0U, 0U) != HPS_BYTE_BUFFER_OK ||
        hps_byte_buffer_view(&buffer, &view) != HPS_BYTE_BUFFER_OK ||
        view.data != NULL || view.size != 0U) {
        return 6;
    }
    return 0;
}
