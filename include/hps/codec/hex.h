#ifndef HPS_CODEC_HEX_H
#define HPS_CODEC_HEX_H

/* Binary octets <-> hexadecimal character representation.
 * Only defined for CHAR_BIT == 8; no invented 8-bit integer fallback.
 * Encoding produces a NUL-terminated string; decoding produces raw bytes.
 * Input and output storage must not overlap. No allocation, no libc.
 */

#include <hps/bytes/view.h>

HPS_BEGIN_DECLS

typedef enum hps_hex_status_e {
    HPS_HEX_OK = 0,
    HPS_HEX_INVALID_ARGUMENT = 1,
    HPS_HEX_NO_SPACE = 2,
    HPS_HEX_INVALID_CHARACTER = 3,
    HPS_HEX_INVALID_LENGTH = 4,
    HPS_HEX_UNSUPPORTED_BYTE_WIDTH = 5
} hps_hex_status_t;

/* Writes exactly 2*length hex chars, then '\0'; *out_length excludes NUL.
 * On error, neither the output bytes nor *out_length is modified.
 * Source is valid when data!=NULL or size==0.
 */
hps_hex_status_t hps_hex_encode(
    const hps_byte_view_t *source, char *destination, size_t capacity,
    size_t *out_length);

/* Decodes exactly length hexadecimal chars, with even length required.
 * Destination must have room for length/2 bytes. Source is NOT required
 * to be NUL terminated. On error, outputs remain unchanged.
 */
hps_hex_status_t hps_hex_decode(
    const char *source, size_t length, unsigned char *destination,
    size_t capacity, size_t *out_length);

HPS_END_DECLS

#endif /* HPS_CODEC_HEX_H */
