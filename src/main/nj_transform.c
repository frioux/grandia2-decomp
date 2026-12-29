/* Points and vectors through the current matrix. */
#include "common.h"

extern s32 njTexClamp;
extern s32 njTexFilterMode;
extern s32 njTexFlip;
extern s32 njTexShadingMode;
extern f32 *njCurrentMatrix;
extern char D_003FD140[];
extern void scePrintf(char *);
extern char D_003FD158[];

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

void njTranslateV(f32 *v) {
    njTranslate(0, v[0], v[1], v[2]);
}

void njTranslateLight(void) {
    scePrintf(D_003FD140);
}

void njTranslateLightV(void) {
    scePrintf(D_003FD158);
}

void njTranslateEx(f32 *m, f32 *v) {
    njTranslate(m, v[0], v[1], v[2]);
}

void njTransposeMatrix(f32 *m) {
    f32 t01, t02, t03, t12, t13, t23;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    t01 = m[1];
    t02 = m[2];
    t03 = m[3];
    t12 = m[6];
    t13 = m[7];
    t23 = m[11];
    m[1] = m[4];
    m[2] = m[8];
    m[3] = m[12];
    m[6] = m[9];
    m[7] = m[13];
    m[11] = m[14];
    m[4] = t01;
    m[8] = t02;
    m[12] = t03;
    m[9] = t12;
    m[13] = t13;
    m[14] = t23;
}
