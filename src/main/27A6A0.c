#include "common.h"

extern s32 func_0027BAB0();
extern s32 func_0027BD40(s32);

s32 func_0027A6A0(void) {
    return 0;
}

s32 func_0027A6A8(void) {
    s32 temp_v0;

    temp_v0 = func_0027BAB0();
    if (temp_v0 == 0) {
        return -3;
    }
    return func_0027BD40(temp_v0);
}
