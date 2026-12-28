#include "common.h"

extern f32 sinf(f32);

/* the easing curves: ease 1 and 2 are cosines, 3 a sine */
f32 func_001F2040(s32 curve, f32 t) {
    switch (curve) {
    case 1:
        t = (f32) ((-(*(f32 (**)(f32)) 0x10192C)((f32) (t * 3.14159265358979)) + 1.0f) * 0.5);
        break;
    case 2:
        t = -(*(f32 (**)(f32)) 0x10192C)((f32) (t * 1.5707963267948966)) + 1.0f;
        break;
    case 3:
        t = (*(f32 (**)(f32)) 0x101978)((f32) (t * 1.5707963267948966));
        break;
    }
    return t;
}
