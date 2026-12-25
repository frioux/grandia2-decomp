#include "common.h"

extern s8 D_0010ACA0;
extern f32 D_0010ACA4;
extern f32 D_0010ACA8;

s32 func_00108670(void) {
    s32 state = 0;

    switch (D_0010ACA0) {
    case 1:
        state = 1;
        D_0010ACA8 -= D_0010ACA4;
        if (D_0010ACA8 <= 0.0f) {
            D_0010ACA8 = 0.0f;
            D_0010ACA0 = 0;
        }
        (*(void (**)(f32))0x100650)(D_0010ACA8);
        break;
    case 2:
        state = 2;
        D_0010ACA8 += D_0010ACA4;
        if (1.0f <= D_0010ACA8) {
            D_0010ACA8 = 1.0f;
            D_0010ACA0 = 0;
        }
        (*(void (**)(f32))0x100650)(D_0010ACA8);
        break;
    }
    return state;
}
