#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} S226E38_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S226E38_arg1;

void ObjGetAngleGuest(S226E38_arg0 *arg0, S226E38_arg1 *arg1) {
    arg1->unk0 = arg0->unk14;
    arg1->unk4 = arg0->unk18;
    arg1->unk8 = arg0->unk1C;
}

typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    f32 unk24;
    f32 unk28;
} S226E58_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S226E58_arg1;

void ObjGetScaleGuest(S226E58_arg0 *arg0, S226E58_arg1 *arg1) {
    arg1->unk0 = arg0->unk20;
    arg1->unk4 = arg0->unk24;
    arg1->unk8 = arg0->unk28;
}

void ObjGetScaleXYZGuest(S226E58_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk20;
    *arg2 = arg0->unk24;
    *arg3 = arg0->unk28;
}

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
} S226E98_arg0;

void ObjTranslateGuest(S226E98_arg0 *arg0, S226E58_arg1 *arg1) {
    arg0->unk8 = (f32) (arg0->unk8 + arg1->unk0);
    arg0->unkC = (f32) (arg0->unkC + arg1->unk4);
    arg0->unk10 = (f32) (arg0->unk10 + arg1->unk8);
}

void ObjTranslateXYZGuest(S226E98_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk8 = (f32) (arg0->unk8 + fparg0);
    arg0->unkC = (f32) (arg0->unkC + fparg1);
    arg0->unk10 = (f32) (arg0->unk10 + fparg2);
}
