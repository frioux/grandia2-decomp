#include "common.h"

extern s32 FieldScratchAlloc(s32);
extern void *D_0023B2C0[];
extern void *D_0023B2C4[];

void func_00228680(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) D_0023B2C0[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0xC0);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) D_0023B2C0[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) D_0023B2C0[0]) + 0)) = arg0;
        *((s32 *) (((u8 *) D_0023B2C0[0]) + 4)) = 0;
    }
}

void func_002286E0(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) D_0023B2C4[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0x30);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) D_0023B2C4[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) D_0023B2C4[0]) + 0)) = arg0;
        *((s32 *) (((u8 *) D_0023B2C4[0]) + 4)) = 0;
    }
}

s32 func_00228740(s32 arg0) {
    return FieldScratchAlloc(arg0 * 0x24);
}
