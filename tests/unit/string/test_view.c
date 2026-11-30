#include <hps/string/view.h>

int main(void)
{
    char text[5] = { 'a', 'b', '\0', 'c', 'd' };
    hps_string_view_t whole;
    hps_string_view_t part;
    hps_string_view_t saved;

    if (hps_string_view_init(&whole, text, sizeof text) !=
        HPS_STRING_VIEW_OK || whole.size != 5U ||
        hps_string_view_subview(&whole, 2U, 2U, &part) !=
        HPS_STRING_VIEW_OK || part.data != text + 2U ||
        part.size != 2U || part.data[0] != '\0') {
        return 1;
    }
    saved = part;
    if (hps_string_view_subview(&whole, 6U, 0U, &part) !=
        HPS_STRING_VIEW_OUT_OF_RANGE ||
        hps_string_view_subview(&whole, 4U, 2U, &part) !=
        HPS_STRING_VIEW_OUT_OF_RANGE || part.data != saved.data ||
        part.size != saved.size) {
        return 2;
    }
    if (hps_string_view_init(&whole, NULL, 0U) != HPS_STRING_VIEW_OK ||
        hps_string_view_subview(&whole, 0U, 0U, &part) !=
        HPS_STRING_VIEW_OK || part.data != NULL || part.size != 0U) {
        return 3;
    }
    return 0;
}
