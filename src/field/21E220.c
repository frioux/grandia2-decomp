#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} S21E220_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S21E220_arg1;

void ChrObjGetAnglePartTex(S21E220_arg0 *arg0, S21E220_arg1 *arg1) {
    arg1->unk0 = arg0->unk18;
    arg1->unk4 = arg0->unk1C;
    arg1->unk8 = arg0->unk20;
}

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} S21E240_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S21E240_arg1;

void ChrObjGetScalePartTex(S21E240_arg0 *arg0, S21E240_arg1 *arg1) {
    arg1->unk0 = arg0->unk24;
    arg1->unk4 = arg0->unk28;
    arg1->unk8 = arg0->unk2C;
}

void ChrObjGetScaleXYZPartTex(S21E240_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk24;
    *arg2 = arg0->unk28;
    *arg3 = arg0->unk2C;
}

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} S21E280_arg0;

void ChrObjTranslatePartTex(S21E280_arg0 *arg0, S21E240_arg1 *arg1) {
    arg0->unkC = (f32) (arg0->unkC + arg1->unk0);
    arg0->unk10 = (f32) (arg0->unk10 + arg1->unk4);
    arg0->unk14 = (f32) (arg0->unk14 + arg1->unk8);
}

void ChrObjTranslateXYZPartTex(S21E280_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unkC = (f32) (arg0->unkC + fparg0);
    arg0->unk10 = (f32) (arg0->unk10 + fparg1);
    arg0->unk14 = (f32) (arg0->unk14 + fparg2);
}
