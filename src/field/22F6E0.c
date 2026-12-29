#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} S22F6E0_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S22F6E0_arg1;

void ChrObjScaleByMiniGameDraw(S22F6E0_arg0 *arg0, S22F6E0_arg1 *arg1) {
    arg0->unk24 = (f32) (arg0->unk24 * arg1->unk0);
    arg0->unk28 = (f32) (arg0->unk28 * arg1->unk4);
    arg0->unk2C = (f32) (arg0->unk2C * arg1->unk8);
}

void ChrObjScaleByXYZMiniGameDraw(S22F6E0_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk24 = (f32) (arg0->unk24 * fparg0);
    arg0->unk28 = (f32) (arg0->unk28 * fparg1);
    arg0->unk2C = (f32) (arg0->unk2C * fparg2);
}

typedef struct {
    u8 pad0[0x38];
    s16 unk38;
    u8 pad3A[0x6];
    f32 unk40;
} S22F740_arg0;

void ChrObjSetMotionMiniGameDraw(S22F740_arg0 *arg0, s16 arg1, f32 fparg0) {
    arg0->unk38 = arg1;
    arg0->unk40 = fparg0;
}
