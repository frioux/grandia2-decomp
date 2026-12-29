#include "common.h"

extern f32 D_00249460;
extern f32 D_00249464;
extern f32 D_00249468;

void LightGetSpecThreshold(f32 *arg0, f32 *arg1, f32 *arg2) {
    if (arg0 != 0) {
        *arg0 = D_00249460;
    }
    if (arg1 != 0) {
        *arg1 = D_00249464;
    }
    if (arg2 != 0) {
        *arg2 = D_00249468;
    }
}
