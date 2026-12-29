#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} S22EA50_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S22EA50_arg1;

void ObjSetAngleMiniGameDraw(S22EA50_arg0 *arg0, S22EA50_arg1 *arg1) {
    arg0->unk14 = (s32) arg1->unk0;
    arg0->unk18 = (s32) arg1->unk4;
    arg0->unk1C = (s32) arg1->unk8;
}

typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    f32 unk24;
    f32 unk28;
} S22EA70_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S22EA70_arg1;

void ObjSetScaleMiniGameDraw(S22EA70_arg0 *arg0, S22EA70_arg1 *arg1) {
    arg0->unk20 = (f32) arg1->unk0;
    arg0->unk24 = (f32) arg1->unk4;
    arg0->unk28 = (f32) arg1->unk8;
}

void ObjSetScaleXYZMiniGameDraw(S22EA70_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk20 = fparg0;
    arg0->unk24 = fparg1;
    arg0->unk28 = fparg2;
}
