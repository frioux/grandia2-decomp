#include "common.h"

extern f32 VuVecDot();
extern f32 InvSqrt(f32);

typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    f32 unk8;
} S21B2A8_arg0;

void VecRotateQuarterDirShadow(S21B2A8_arg0 *arg0) {
    f32 temp_f0;

    temp_f0 = -arg0->unk8;
    arg0->unk8 = arg0->unk0;
    arg0->unk0 = temp_f0;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S21B2C0_arg0;

void VecNormalizeDirShadow(S21B2C0_arg0 *arg0) {
    f32 temp_f0;
    temp_f0 = InvSqrt(VuVecDot(arg0, arg0));
    arg0->unk0 = (f32) ((arg0->unk0) * temp_f0);
    arg0->unk4 = (f32) ((arg0->unk4) * temp_f0);
    arg0->unk8 = (f32) ((arg0->unk8) * temp_f0);
}
