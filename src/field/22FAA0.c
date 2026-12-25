#include "common.h"

extern s32 func_00191E68(s32, s32);
extern s16 D_0023B8D8;
extern s16 D_0023B8DA;

void func_0022FAA0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 4);
    *arg2 = *(f32 *)((u8 *)(arg0) + 8);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0xC);
}

void func_0022FAC0(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) | 1);
}

void func_0022FAD0(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) & 0xFE);
}

void func_0022FAE0(void) {
    if (D_0023B8D8 == 0) {
        D_0023B8D8 = 1;
        D_0023B8DA = func_00191E68(0, 0x13) & 7;
    }
}
