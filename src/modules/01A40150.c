#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01A40248();
extern s32 func_01A40D80();
extern s32 func_01A41248();
extern s32 func_01A420F0();

void func_01A40150(s32 a0, s32 a1) {
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_01A420F0;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_01A40248;
        break;
    case 164:
        M(s32, a0, 0xe8) = func_01A40D80;
        break;
    case 165:
        M(s32, a0, 0xe8) = func_01A41248;
        break;
    default:
        ActionSetHandler(a0, a1);
    }
}
