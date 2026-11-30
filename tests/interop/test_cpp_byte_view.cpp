#include <hps/bytes/view.h>

int main()
{
    const unsigned char bytes[3] = { 1U, 2U, 3U };
    hps_byte_view_t view;
    hps_byte_view_t slice;
    unsigned char value = 0U;

    if (hps_byte_view_init(&view, bytes, sizeof bytes) != HPS_BYTE_VIEW_OK) {
        return 1;
    }
    if (hps_byte_view_subview(&view, 1U, 2U, &slice) != HPS_BYTE_VIEW_OK ||
        slice.data != &bytes[1] || slice.size != 2U) {
        return 2;
    }
    if (hps_byte_view_at(&slice, 1U, &value) != HPS_BYTE_VIEW_OK ||
        value != 3U) {
        return 3;
    }
    return 0;
}
