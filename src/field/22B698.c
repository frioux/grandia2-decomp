#include "common.h"

typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    f32 unk24;
    f32 unk28;
} S22B698_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S22B698_arg1;

void ObjScaleByMiniGame(S22B698_arg0 *arg0, S22B698_arg1 *arg1) {
    arg0->unk20 = (f32) (arg0->unk20 * arg1->unk0);
    arg0->unk24 = (f32) (arg0->unk24 * arg1->unk4);
    arg0->unk28 = (f32) (arg0->unk28 * arg1->unk8);
}

void ObjScaleByXYZMiniGame(S22B698_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk20 = (f32) (arg0->unk20 * fparg0);
    arg0->unk24 = (f32) (arg0->unk24 * fparg1);
    arg0->unk28 = (f32) (arg0->unk28 * fparg2);
}
