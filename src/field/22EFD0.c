#include "common.h"

void ChrObjSetAlphaMiniGameDraw(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

typedef struct {
    u8 pad0[0x36];
    u8 unk36;
} S22EFD8_arg0;

void ChrObjGetAlphaMiniGameDraw(S22EFD8_arg0 *arg0, s32 *arg1) {
    *arg1 = (s32) arg0->unk36;
}

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} S22EFE8_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S22EFE8_arg1;

void ChrObjSetPositionMiniGameDraw(S22EFE8_arg0 *arg0, S22EFE8_arg1 *arg1) {
    arg0->unkC = arg1->unk0;
    arg0->unk10 = arg1->unk4;
    arg0->unk14 = arg1->unk8;
}

void ChrObjSetPositionXYZMiniGameDraw(S22EFE8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unkC = fparg0;
    arg0->unk10 = fparg1;
    arg0->unk14 = fparg2;
}
