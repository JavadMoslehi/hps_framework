#include <hps/bytes/cursor.h>

static int test_init_and_remaining(void)
{
    unsigned char bytes[3] = { 1U, 2U, 3U };
    hps_byte_view_t view;
    hps_byte_cursor_t cursor;
    hps_byte_cursor_t saved;
    size_t remaining;

    if (hps_byte_view_init(&view, bytes, sizeof bytes) != HPS_BYTE_VIEW_OK) {
        return 1;
    }
    cursor.source = view;
    cursor.position = 2U;
    saved = cursor;
    if (hps_byte_cursor_init(NULL, &view) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_init(&cursor, NULL) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        cursor.source.data != saved.source.data ||
        cursor.source.size != saved.source.size ||
        cursor.position != saved.position) {
        return 2;
    }
    if (hps_byte_cursor_init(&cursor, &view) != HPS_BYTE_CURSOR_OK ||
        cursor.source.data != bytes || cursor.position != 0U) {
        return 3;
    }
    remaining = 99U;
    if (hps_byte_cursor_remaining(&cursor, &remaining) !=
        HPS_BYTE_CURSOR_OK || remaining != sizeof bytes) {
        return 4;
    }
    if (hps_byte_cursor_remaining(&cursor, &cursor.position) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_remaining(&cursor, &cursor.source.size) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT || cursor.position != 0U ||
        cursor.source.size != sizeof bytes) {
        return 5;
    }
    if (hps_byte_cursor_remaining(NULL, &remaining) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_remaining(&cursor, NULL) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT || remaining != sizeof bytes) {
        return 6;
    }
    view.data = NULL;
    view.size = 1U;
    saved = cursor;
    if (hps_byte_cursor_init(&cursor, &view) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        cursor.source.data != saved.source.data ||
        cursor.position != saved.position) {
        return 7;
    }
    return 0;
}

static int test_read_and_skip(void)
{
    unsigned char bytes[4] = { 10U, 20U, 30U, 40U };
    hps_byte_view_t view;
    hps_byte_cursor_t cursor;
    unsigned char value;
    size_t remaining;

    if (hps_byte_view_init(&view, bytes, sizeof bytes) != HPS_BYTE_VIEW_OK ||
        hps_byte_cursor_init(&cursor, &view) != HPS_BYTE_CURSOR_OK) {
        return 1;
    }
    value = 0U;
    if (hps_byte_cursor_read_u8(&cursor, &value) != HPS_BYTE_CURSOR_OK ||
        value != 10U || cursor.position != 1U) {
        return 2;
    }
    if (hps_byte_cursor_skip(&cursor, 2U) != HPS_BYTE_CURSOR_OK ||
        cursor.position != 3U) {
        return 3;
    }
    if (hps_byte_cursor_read_u8(&cursor, &value) != HPS_BYTE_CURSOR_OK ||
        value != 40U || cursor.position != sizeof bytes) {
        return 4;
    }
    if (hps_byte_cursor_read_u8(&cursor, &value) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA || value != 40U ||
        cursor.position != sizeof bytes) {
        return 5;
    }
    if (hps_byte_cursor_skip(&cursor, 0U) != HPS_BYTE_CURSOR_OK ||
        hps_byte_cursor_skip(&cursor, 1U) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA ||
        hps_byte_cursor_skip(&cursor, (size_t)-1) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA ||
        cursor.position != sizeof bytes) {
        return 6;
    }
    remaining = 999U;
    if (hps_byte_cursor_remaining(&cursor, &remaining) !=
        HPS_BYTE_CURSOR_OK || remaining != 0U) {
        return 7;
    }
    if (hps_byte_cursor_read_u8(&cursor, NULL) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_read_u8(NULL, &value) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_skip(NULL, 0U) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT) {
        return 8;
    }
    return 0;
}

static int test_read_view(void)
{
    unsigned char bytes[4] = { 1U, 2U, 3U, 4U };
    hps_byte_view_t source;
    hps_byte_view_t result;
    hps_byte_view_t saved;
    hps_byte_cursor_t cursor;

    if (hps_byte_view_init(&source, bytes, sizeof bytes) !=
        HPS_BYTE_VIEW_OK ||
        hps_byte_cursor_init(&cursor, &source) != HPS_BYTE_CURSOR_OK) {
        return 1;
    }
    if (hps_byte_cursor_read_view(&cursor, 2U, &result) !=
        HPS_BYTE_CURSOR_OK || result.data != bytes || result.size != 2U ||
        cursor.position != 2U) {
        return 2;
    }
    saved = result;
    if (hps_byte_cursor_read_view(&cursor, 3U, &result) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA ||
        hps_byte_cursor_read_view(&cursor, (size_t)-1, &result) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA ||
        result.data != saved.data || result.size != saved.size ||
        cursor.position != 2U) {
        return 3;
    }
    if (hps_byte_cursor_read_view(&cursor, 2U, &result) !=
        HPS_BYTE_CURSOR_OK || result.data != &bytes[2] ||
        result.size != 2U || cursor.position != sizeof bytes) {
        return 4;
    }
    if (hps_byte_cursor_read_view(&cursor, 0U, &result) !=
        HPS_BYTE_CURSOR_OK || result.data != &bytes[4] ||
        result.size != 0U || cursor.position != sizeof bytes) {
        return 5;
    }
    saved = result;
    if (hps_byte_cursor_read_view(&cursor, 0U, &cursor.source) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_read_view(&cursor, 0U, NULL) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        result.data != saved.data || result.size != saved.size ||
        cursor.position != sizeof bytes ||
        cursor.source.size != sizeof bytes) {
        return 6;
    }
    return 0;
}

static int test_empty_and_invalid_state(void)
{
    hps_byte_view_t source;
    hps_byte_view_t result;
    hps_byte_view_t saved;
    hps_byte_cursor_t cursor;
    size_t remaining;
    unsigned char value;

    if (hps_byte_view_init(&source, NULL, 0U) != HPS_BYTE_VIEW_OK ||
        hps_byte_cursor_init(&cursor, &source) != HPS_BYTE_CURSOR_OK ||
        hps_byte_cursor_read_view(&cursor, 0U, &result) !=
        HPS_BYTE_CURSOR_OK || result.data != NULL || result.size != 0U) {
        return 1;
    }
    value = 77U;
    if (hps_byte_cursor_read_u8(&cursor, &value) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA ||
        hps_byte_cursor_skip(&cursor, 1U) !=
        HPS_BYTE_CURSOR_INSUFFICIENT_DATA ||
        value != 77U || cursor.position != 0U) {
        return 2;
    }
    saved = result;
    cursor.source.size = 1U;
    remaining = 55U;
    if (hps_byte_cursor_remaining(&cursor, &remaining) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_read_u8(&cursor, &value) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_read_view(&cursor, 0U, &result) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_skip(&cursor, 0U) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        remaining != 55U || value != 77U ||
        result.data != saved.data || result.size != saved.size) {
        return 3;
    }
    cursor.source = source;
    cursor.position = 1U;
    if (hps_byte_cursor_remaining(&cursor, &remaining) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        hps_byte_cursor_read_u8(&cursor, &value) !=
        HPS_BYTE_CURSOR_INVALID_ARGUMENT ||
        cursor.position != 1U) {
        return 4;
    }
    return 0;
}

int main(void)
{
    int result;

    result = test_init_and_remaining();
    if (result != 0) {
        return result;
    }
    result = test_read_and_skip();
    if (result != 0) {
        return result + 20;
    }
    result = test_read_view();
    if (result != 0) {
        return result + 40;
    }
    result = test_empty_and_invalid_state();
    if (result != 0) {
        return result + 60;
    }
    return 0;
}
