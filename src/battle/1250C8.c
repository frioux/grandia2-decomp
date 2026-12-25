#include "common.h"

extern f32 D_0016D760;

void func_001250C8(f32 value) {
    if (value < 0.0f) {
        D_0016D760 = 0.0f;
    } else if (1.0f <= value) {
        D_0016D760 = 1.0f;
    } else {
        D_0016D760 = value;
    }
}
