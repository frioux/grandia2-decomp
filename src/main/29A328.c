/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

s64 labs(s64 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}
