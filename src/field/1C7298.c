#include "common.h"

/* the largest power of ten not above x (1 for less than 10) */
s32 Pow10Floor(s32 x) {
    s32 v;

    for (v = 10;; v *= 10) {
        if (x < v) {
            return v / 10;
        }
    }
}
