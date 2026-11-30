#include <hps/bytes/mutable_view.h>

int main()
{
    unsigned char bytes[3] = { 4U, 5U, 6U };
    hps_mutable_byte_view_t writable;
    hps_mutable_byte_view_t slice;
    hps_byte_view_t readable;
    unsigned char value = 0U;

    if (hps_mutable_byte_view_init(&writable, bytes, sizeof bytes) !=
        HPS_BYTE_VIEW_OK) {
        return 1;
    }
    if (hps_mutable_byte_view_subview(&writable, 1U, 2U, &slice) !=
        HPS_BYTE_VIEW_OK || slice.data != &bytes[1]) {
        return 2;
    }
    if (hps_mutable_byte_view_set(&slice, 1U, 88U) != HPS_BYTE_VIEW_OK ||
        bytes[2] != 88U) {
        return 3;
    }
    if (hps_mutable_byte_view_to_read_only(&slice, &readable) !=
        HPS_BYTE_VIEW_OK ||
        hps_byte_view_at(&readable, 1U, &value) != HPS_BYTE_VIEW_OK ||
        value != 88U) {
        return 4;
    }
    return 0;
}
