#include "common.h"

extern s32 FieldStaticAlloc32(s32);
extern u32 gBattleParams;
extern s32 D_0023A238;

void LightGetPositionXYZState(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 4);
    *arg2 = *(f32 *)((u8 *)(arg0) + 8);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0xC);
}

void LightOnState(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) | 1);
}

void LightOffState(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) & 0xFE);
}

void func_001FAD70(void) {
    D_0023A238 = 0;
    gBattleParams = FieldStaticAlloc32(0x228);
}
