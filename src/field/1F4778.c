#include "common.h"

f32 VecDotMoveCmd(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
