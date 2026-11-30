#include <hps/memory/operations.h>

/* Exhaustively compare all valid moves in a small array against an
 * independent snapshot oracle. No dynamic allocation or hosted libc.
 */
int main(void)
{
    unsigned char actual[12];
    unsigned char expected[12];
    size_t destination;
    size_t source;
    size_t count;
    size_t i;

    for (source = 0U; source <= sizeof actual; ++source) {
        for (destination = 0U; destination <= sizeof actual; ++destination) {
            for (count = 0U; count <= sizeof actual; ++count) {
                for (i = 0U; i < sizeof actual; ++i) {
                    actual[i] = (unsigned char)i;
                    expected[i] = (unsigned char)i;
                }
                if (count <= sizeof actual - source &&
                    count <= sizeof actual - destination) {
                    for (i = 0U; i < count; ++i) {
                        expected[destination + i] = (unsigned char)(source + i);
                    }
                    if (hps_memory_move_within(actual, sizeof actual,
                                               destination, source, count) !=
                        HPS_MEMORY_OK) {
                        return 1;
                    }
                } else {
                    if (hps_memory_move_within(actual, sizeof actual,
                                               destination, source, count) !=
                        HPS_MEMORY_OUT_OF_RANGE) {
                        return 2;
                    }
                }
                for (i = 0U; i < sizeof actual; ++i) {
                    if (actual[i] != expected[i]) {
                        return 3;
                    }
                }
            }
        }
    }
    return 0;
}
