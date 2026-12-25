#include "common.h"

extern s32 func_0019D910(s16);
extern s32 func_0019DCF0(s32, s16, s32);
extern void func_0019DF68(s32);

s32 func_001D6F60(s16 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_0019D910(arg0);
    if (func_0019DCF0(temp_v0, arg0, arg1) == -8) {
        func_0019DF68(temp_v0);
    }
    return temp_v0;
}
