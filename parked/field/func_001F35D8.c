#include "common.h"

/* score 120. The disc loads the arctangent routine after the first subtraction. */

/* The heading in degrees from one place to another. */
f32 func_001F35D8(f32 *to, f32 *from) {
    f32 x = to[0] - from[0];
    f32 z = to[2] - from[2];
    f32 r = (*(f32 (**)(f32))0x101904)(x / (*(f32 (**)(f32))0x100A4C)(x * x + z * z));
    f32 a = (double)r * 180.0 / 3.141592;

    if (from[2] > to[2]) {
        a -= 90.0f;
        if (a < 0.0f) {
            a += 360.0f;
        }
    } else {
        a = 270.0f - a;
    }
    return a;
}
