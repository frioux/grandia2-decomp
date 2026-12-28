#include "common.h"

extern f32 func_002112B0(s32);

void func_002113C0(void *arg0, s32 arg1, s32 arg2) {
    f32 temp_f0;

    temp_f0 = func_002112B0(arg2);
    if (arg2 != 0x7FFFFFFF) {
        switch (arg1) {                             
        case 0:
            *(f32 *)((u8 *)(arg0) + 4) = temp_f0;
            break;
        case 1:
            *(f32 *)((u8 *)(arg0) + 8) = temp_f0;
            break;
        case 2:
            *(f32 *)((u8 *)(arg0) + 0xC) = temp_f0;
            break;
        }
    }
}

typedef struct {
    u8 pad0[0x1C];
    s32 angle2;
    u8 pad20[0x34];
    s32 angle0;
    s32 angle1;
} S211458;

extern s32 D_00248FEC;
extern s32 D_00248FF0;
extern s32 D_00248FB4;
extern s32 D_0024905C;
extern s32 D_00249060;
extern s32 D_00249024;

void func_00211458(S211458 *out, s32 axis, s32 value) {
    f32 v = func_002112B0(value);

    if (value == 0x7FFFFFFE) {
        return;
    }
    if (value == 0x7FFFFFFB) {
        switch (axis) {
        case 0:
            out->angle0 = D_00248FEC;
            break;
        case 1:
            out->angle1 = D_00248FF0;
            break;
        case 2:
            out->angle2 = D_00248FB4;
            break;
        }
    } else if (value == 0x7FFFFFFA) {
        switch (axis) {
        case 0:
            out->angle0 = D_0024905C;
            break;
        case 1:
            out->angle1 = D_00249060;
            break;
        case 2:
            out->angle2 = D_00249024;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            out->angle0 = (v * 65536.0) / 360.0;
            break;
        case 1:
            out->angle1 = (v * 65536.0) / 360.0;
            break;
        case 2:
            out->angle2 = (v * 65536.0) / 360.0;
            break;
        }
    }
}
