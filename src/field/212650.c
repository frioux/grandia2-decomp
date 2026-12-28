#include "common.h"

f32 func_00212650(f32 a) {
    if (a > 0.0f) {
        while (a > 180.0f) {
            a -= 360.0f;
        }
    } else {
        while (a < -180.0f) {
            a += 360.0f;
        }
    }
    return a;
}
