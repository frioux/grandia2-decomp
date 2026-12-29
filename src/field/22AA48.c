#include "common.h"

extern f32 VuVecDot();
extern f32 InvSqrt(f32);

typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    f32 unk8;
} S22AA48_arg0;

void VecRotateQuarterDirMiniGame(S22AA48_arg0 *arg0) {
    f32 temp_f0;

    temp_f0 = -arg0->unk8;
    arg0->unk8 = arg0->unk0;
    arg0->unk0 = temp_f0;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S22AA60_arg0;

void VecNormalizeDirMiniGame(S22AA60_arg0 *arg0) {
    f32 temp_f0;
    temp_f0 = InvSqrt(VuVecDot(arg0, arg0));
    arg0->unk0 = (f32) ((arg0->unk0) * temp_f0);
    arg0->unk4 = (f32) ((arg0->unk4) * temp_f0);
    arg0->unk8 = (f32) ((arg0->unk8) * temp_f0);
}
