#include <hps/bytes/view.h>

static int test_init(void)
{
    unsigned char storage[4] = { 0U };
    hps_byte_view_t view;
    hps_byte_view_t saved;

    view.data = storage;
    view.size = sizeof storage;
    saved = view;

    if (hps_byte_view_init(NULL, storage, sizeof storage) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 1;
    }
    if (hps_byte_view_init(&view, NULL, 1U) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 2;
    }
    if (view.data != saved.data || view.size != saved.size) {
        return 3;
    }
    if (hps_byte_view_init(&view, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        view.data != NULL || view.size != 0U) {
        return 4;
    }
    if (hps_byte_view_init(&view, storage, 0U) != HPS_BYTE_VIEW_OK ||
        view.data != storage || view.size != 0U) {
        return 5;
    }
    if (hps_byte_view_init(&view, storage, sizeof storage) != HPS_BYTE_VIEW_OK ||
        view.data != storage || view.size != sizeof storage) {
        return 6;
    }
    return 0;
}

static int test_subview(void)
{
    unsigned char storage[4] = { 0U };
    hps_byte_view_t source;
    hps_byte_view_t result;
    hps_byte_view_t saved;

    if (hps_byte_view_init(&source, storage, sizeof storage) !=
        HPS_BYTE_VIEW_OK) {
        return 1;
    }
    if (hps_byte_view_subview(&source, 1U, 2U, &result) != HPS_BYTE_VIEW_OK ||
        result.data != &storage[1] || result.size != 2U) {
        return 2;
    }
    if (hps_byte_view_subview(&source, 4U, 0U, &result) != HPS_BYTE_VIEW_OK ||
        result.data != &storage[4] || result.size != 0U) {
        return 3;
    }
    saved = result;
    if (hps_byte_view_subview(&source, 5U, 0U, &result) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE ||
        result.data != saved.data || result.size != saved.size) {
        return 4;
    }
    if (hps_byte_view_subview(&source, 1U, (size_t)-1, &result) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE ||
        result.data != saved.data || result.size != saved.size) {
        return 5;
    }
    if (hps_byte_view_subview(&source, 2U, 1U, &source) != HPS_BYTE_VIEW_OK ||
        source.data != &storage[2] || source.size != 1U) {
        return 6;
    }
    if (hps_byte_view_subview(NULL, 0U, 0U, &result) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        hps_byte_view_subview(&source, 0U, 0U, NULL) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 7;
    }
    source.data = NULL;
    source.size = 1U;
    if (hps_byte_view_subview(&source, 0U, 0U, &result) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        result.data != saved.data || result.size != saved.size) {
        return 8;
    }
    if (hps_byte_view_init(&source, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        hps_byte_view_subview(&source, 0U, 0U, &result) != HPS_BYTE_VIEW_OK ||
        result.data != NULL || result.size != 0U) {
        return 9;
    }
    return 0;
}

static int test_at(void)
{
    unsigned char storage[4] = { 0U, 127U, 255U, 42U };
    hps_byte_view_t view;
    unsigned char value;

    if (hps_byte_view_init(&view, storage, sizeof storage) != HPS_BYTE_VIEW_OK) {
        return 1;
    }
    value = 0U;
    if (hps_byte_view_at(&view, 2U, &value) != HPS_BYTE_VIEW_OK ||
        value != 255U) {
        return 2;
    }
    value = 99U;
    if (hps_byte_view_at(&view, 4U, &value) != HPS_BYTE_VIEW_OUT_OF_RANGE ||
        value != 99U) {
        return 3;
    }
    if (hps_byte_view_at(&view, (size_t)-1, &value) !=
        HPS_BYTE_VIEW_OUT_OF_RANGE || value != 99U) {
        return 4;
    }
    if (hps_byte_view_at(NULL, 0U, &value) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT ||
        hps_byte_view_at(&view, 0U, NULL) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT) {
        return 5;
    }
    view.data = NULL;
    view.size = 1U;
    if (hps_byte_view_at(&view, 0U, &value) !=
        HPS_BYTE_VIEW_INVALID_ARGUMENT || value != 99U) {
        return 6;
    }
    if (hps_byte_view_init(&view, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        hps_byte_view_at(&view, 0U, &value) != HPS_BYTE_VIEW_OUT_OF_RANGE ||
        value != 99U) {
        return 7;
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
    result = test_at();
    if (result != 0) {
        return result + 40;
    }
    return 0;
}
