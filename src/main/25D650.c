#include "common.h"

extern s32 njTexClamp;
extern s32 njTexFilterMode;
extern s32 njTexFlip;
extern s32 njTexShadingMode;
extern void *njCurrentMatrix;

void njTextureClamp(s32 value) {
    njTexClamp = value;
}

void njTextureFilterMode(s32 value) {
    njTexFilterMode = value;
}

void njTextureFlip(s32 value) {
    njTexFlip = value;
}

void njTextureShadingMode(s32 value) {
    njTexShadingMode = value;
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

void njTranslateCameraPosition(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) (*(f32 *)((u8 *)(arg0) + 0) + fparg0);
    *(f32 *)((u8 *)(arg0) + 4) = (f32) (*(f32 *)((u8 *)(arg0) + 4) + fparg1);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + fparg2);
}
