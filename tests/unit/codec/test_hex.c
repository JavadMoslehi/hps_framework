#include <hps/codec/hex.h>
#include <limits.h>

int main(void)
{
#if CHAR_BIT == 8
    unsigned char bytes[3] = { 0U, 0xA1U, 0xFFU };
    unsigned char decoded[4] = { 8U, 8U, 8U, 8U };
    char encoded[8] = { 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X' };
    hps_byte_view_t view;
    size_t length;

    view.data = bytes;
    view.size = sizeof bytes;
    length = 70U;
    if (hps_hex_encode(&view, encoded, sizeof encoded, &length) !=
        HPS_HEX_OK || length != 6U || encoded[0] != '0' ||
        encoded[1] != '0' || encoded[2] != 'A' || encoded[3] != '1' ||
        encoded[4] != 'F' || encoded[5] != 'F' || encoded[6] != '\0') {
        return 1;
    }
    if (hps_hex_decode("00a1Ff", 6U, decoded, sizeof decoded, &length) !=
        HPS_HEX_OK || length != 3U || decoded[0] != 0U ||
        decoded[1] != 0xA1U || decoded[2] != 0xFFU || decoded[3] != 8U) {
        return 2;
    }
    length = 50U;
    decoded[0] = 9U;
    if (hps_hex_decode("7G", 2U, decoded, sizeof decoded, &length) !=
        HPS_HEX_INVALID_CHARACTER || decoded[0] != 9U || length != 50U ||
        hps_hex_decode("7", 1U, decoded, sizeof decoded, &length) !=
        HPS_HEX_INVALID_LENGTH ||
        hps_hex_decode("7A", 2U, decoded, 0U, &length) != HPS_HEX_NO_SPACE) {
        return 3;
    }
    encoded[0] = 'X';
    if (hps_hex_encode(&view, encoded, 6U, &length) != HPS_HEX_NO_SPACE ||
        encoded[0] != 'X' || length != 50U ||
        hps_hex_encode(NULL, encoded, sizeof encoded, &length) !=
        HPS_HEX_INVALID_ARGUMENT) {
        return 4;
    }
    view.data = NULL;
    view.size = 0U;
    if (hps_hex_encode(&view, encoded, sizeof encoded, &length) != HPS_HEX_OK ||
        encoded[0] != '\0' || length != 0U ||
        hps_hex_decode(NULL, 0U, NULL, 0U, &length) != HPS_HEX_OK ||
        length != 0U) {
        return 5;
    }
    return 0;
#else
    hps_byte_view_t empty;
    char destination[1] = { 'X' };
    size_t length;

    empty.data = NULL;
    empty.size = 0U;
    length = 9U;
    if (hps_hex_encode(&empty, destination, sizeof destination, &length) !=
        HPS_HEX_UNSUPPORTED_BYTE_WIDTH || destination[0] != 'X' ||
        length != 9U ||
        hps_hex_decode(NULL, 0U, NULL, 0U, &length) !=
        HPS_HEX_UNSUPPORTED_BYTE_WIDTH || length != 9U) {
        return 1;
    }
    return 0;
#endif
}
