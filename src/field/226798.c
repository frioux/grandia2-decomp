#include "common.h"

extern f32 FieldVecDot();
extern f32 FieldInvSqrt(f32);

typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    f32 unk8;
} S226798_arg0;

void func_00226798(S226798_arg0 *arg0) {
    f32 temp_f0;

    temp_f0 = -arg0->unk8;
    arg0->unk8 = arg0->unk0;
    arg0->unk0 = temp_f0;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S2267B0_arg0;

void func_002267B0(S2267B0_arg0 *arg0) {
    f32 temp_f0;
    temp_f0 = FieldInvSqrt(FieldVecDot(arg0, arg0));
    arg0->unk0 = (f32) ((arg0->unk0) * temp_f0);
    arg0->unk4 = (f32) ((arg0->unk4) * temp_f0);
    arg0->unk8 = (f32) ((arg0->unk8) * temp_f0);
}
