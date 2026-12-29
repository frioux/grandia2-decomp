#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01980180();
extern s32 func_01980588();
extern s32 func_019809B8();

void func_01980088(s32 a0, s32 a1) {
    switch (a1) {
    case 65:
        M(s32, a0, 0xe8) = func_01980588;
        break;
    case 66:
        M(s32, a0, 0xe8) = func_01980588;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_01980180;
        break;
    case 165:
        M(s32, a0, 0xe8) = func_019809B8;
        break;
    default:
        ActionSetHandler(a0, a1);
    }
}
