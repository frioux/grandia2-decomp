#include "common.h"

extern s32 D_002E8468;
extern s32 D_002E8464;
extern s32 D_002E846C;
extern s32 D_002E8474;
extern void *njCurrentMatrix;

void njTextureClamp(s32 value) {
    D_002E8468 = value;
}

void njTextureFilterMode(s32 value) {
    D_002E8464 = value;
}

void njTextureFlip(s32 value) {
    D_002E846C = value;
}

void njTextureShadingMode(s32 value) {
    D_002E8474 = value;
}

void njTranslate(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = njCurrentMatrix;
    }
    *(f32 *)((u8 *)(var_a0) + 0x30) = (f32) (*(f32 *)((u8 *)(var_a0) + 0x30) + ((fparg0 * *(f32 *)((u8 *)(var_a0) + 0)) + (fparg1 * *(f32 *)((u8 *)(var_a0) + 0x10)) + (fparg2 * *(f32 *)((u8 *)(var_a0) + 0x20))));
    *(f32 *)((u8 *)(var_a0) + 0x34) = (f32) (*(f32 *)((u8 *)(var_a0) + 0x34) + ((fparg0 * *(f32 *)((u8 *)(var_a0) + 4)) + (fparg1 * *(f32 *)((u8 *)(var_a0) + 0x14)) + (fparg2 * *(f32 *)((u8 *)(var_a0) + 0x24))));
    *(f32 *)((u8 *)(var_a0) + 0x38) = (f32) (*(f32 *)((u8 *)(var_a0) + 0x38) + ((fparg0 * *(f32 *)((u8 *)(var_a0) + 8)) + (fparg1 * *(f32 *)((u8 *)(var_a0) + 0x18)) + (fparg2 * *(f32 *)((u8 *)(var_a0) + 0x28))));
    *(f32 *)((u8 *)(var_a0) + 0x3C) = (f32) (*(f32 *)((u8 *)(var_a0) + 0x3C) + ((fparg0 * *(f32 *)((u8 *)(var_a0) + 0xC)) + (fparg1 * *(f32 *)((u8 *)(var_a0) + 0x1C)) + (fparg2 * *(f32 *)((u8 *)(var_a0) + 0x2C))));
}

void func_0025D758(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) (*(f32 *)((u8 *)(arg0) + 0) + fparg0);
    *(f32 *)((u8 *)(arg0) + 4) = (f32) (*(f32 *)((u8 *)(arg0) + 4) + fparg1);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + fparg2);
}
