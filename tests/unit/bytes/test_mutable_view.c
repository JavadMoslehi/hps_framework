#include <hps/bytes/mutable_view.h>

static int test_init(void)
{
    unsigned char bytes[4] = { 0U, 1U, 2U, 3U };
    hps_mutable_byte_view_t view;
    hps_mutable_byte_view_t original;

    view.data = bytes;
    view.size = sizeof bytes;
    original = view;

    if (hps_mutable_byte_view_init(NULL, bytes, sizeof bytes) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 1;
    }
    if (hps_mutable_byte_view_init(&view, NULL, 1U) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        view.data != original.data || view.size != original.size) {
        return 2;
    }
    if (hps_mutable_byte_view_init(&view, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        view.data != NULL || view.size != 0U) {
        return 3;
    }
    if (hps_mutable_byte_view_init(&view, bytes, 0U) != HPS_BYTE_VIEW_OK ||
        view.data != bytes || view.size != 0U) {
        return 4;
    }
    if (hps_mutable_byte_view_init(&view, bytes, sizeof bytes) !=
        HPS_BYTE_VIEW_OK || view.data != bytes || view.size != sizeof bytes) {
        return 5;
    }
    return 0;
}

static int test_subview(void)
{
    unsigned char bytes[4] = { 9U, 8U, 7U, 6U };
    hps_mutable_byte_view_t source;
    hps_mutable_byte_view_t slice;
    hps_mutable_byte_view_t saved;

    if (hps_mutable_byte_view_init(&source, bytes, sizeof bytes) !=
        HPS_BYTE_VIEW_OK) {
        return 1;
    }
    if (hps_mutable_byte_view_subview(&source, 1U, 2U, &slice) !=
        HPS_BYTE_VIEW_OK || slice.data != &bytes[1] || slice.size != 2U) {
        return 2;
    }
    if (hps_mutable_byte_view_subview(&source, 4U, 0U, &slice) !=
        HPS_BYTE_VIEW_OK || slice.data != &bytes[4] || slice.size != 0U) {
        return 3;
    }
    saved = slice;
    if (hps_mutable_byte_view_subview(&source, 5U, 0U, &slice) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE ||
        slice.data != saved.data || slice.size != saved.size) {
        return 4;
    }
    if (hps_mutable_byte_view_subview(&source, 1U, (size_t)-1, &slice) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE ||
        slice.data != saved.data || slice.size != saved.size) {
        return 5;
    }
    if (hps_mutable_byte_view_subview(&source, 2U, 1U, &source) !=
        HPS_BYTE_VIEW_OK || source.data != &bytes[2] || source.size != 1U) {
        return 6;
    }
    if (hps_mutable_byte_view_subview(NULL, 0U, 0U, &slice) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        hps_mutable_byte_view_subview(&source, 0U, 0U, NULL) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 7;
    }
    source.data = NULL;
    source.size = 1U;
    if (hps_mutable_byte_view_subview(&source, 0U, 0U, &slice) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        slice.data != saved.data || slice.size != saved.size) {
        return 8;
    }
    if (hps_mutable_byte_view_init(&source, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        hps_mutable_byte_view_subview(&source, 0U, 0U, &slice) !=
        HPS_BYTE_VIEW_OK || slice.data != NULL || slice.size != 0U) {
        return 9;
    }
    return 0;
}

static int test_write_and_read_only(void)
{
    unsigned char bytes[4] = { 11U, 22U, 33U, 44U };
    hps_mutable_byte_view_t writable;
    hps_byte_view_t readable;
    hps_byte_view_t saved;
    unsigned char value;

    if (hps_mutable_byte_view_init(&writable, bytes, sizeof bytes) !=
        HPS_BYTE_VIEW_OK) {
        return 1;
    }
    if (hps_mutable_byte_view_set(&writable, 2U, 99U) != HPS_BYTE_VIEW_OK ||
        bytes[2] != 99U || bytes[1] != 22U || bytes[3] != 44U) {
        return 2;
    }
    if (hps_mutable_byte_view_set(&writable, 4U, 0U) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE || bytes[2] != 99U ||
        hps_mutable_byte_view_set(&writable, (size_t)-1, 0U) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE) {
        return 3;
    }
    if (hps_mutable_byte_view_set(NULL, 0U, 0U) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 4;
    }
    if (hps_mutable_byte_view_to_read_only(&writable, &readable) !=
        HPS_BYTE_VIEW_OK || readable.data != bytes ||
        readable.size != sizeof bytes) {
        return 5;
    }
    value = 0U;
    if (hps_byte_view_at(&readable, 2U, &value) != HPS_BYTE_VIEW_OK ||
        value != 99U) {
        return 6;
    }
    saved = readable;
    if (hps_mutable_byte_view_to_read_only(NULL, &readable) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        hps_mutable_byte_view_to_read_only(&writable, NULL) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        readable.data != saved.data || readable.size != saved.size) {
        return 7;
    }
    writable.data = NULL;
    writable.size = 1U;
    if (hps_mutable_byte_view_set(&writable, 0U, 77U) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        hps_mutable_byte_view_to_read_only(&writable, &readable) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT || bytes[0] != 11U ||
        readable.data != saved.data || readable.size != saved.size) {
        return 8;
    }
    if (hps_mutable_byte_view_init(&writable, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        hps_mutable_byte_view_set(&writable, 0U, 0U) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE ||
        hps_mutable_byte_view_to_read_only(&writable, &readable) !=
        HPS_BYTE_VIEW_OK || readable.data != NULL || readable.size != 0U) {
        return 9;
    }
    return 0;
}

int main(void)
{
    int result;

    result = test_init();
    if (result != 0) {
        return result;
    }
    result = test_subview();
    if (result != 0) {
        return result + 20;
    }
    result = test_write_and_read_only();
    if (result != 0) {
        return result + 40;
    }
    return 0;
}
