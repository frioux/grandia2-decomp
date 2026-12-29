#include "common.h"

extern f32 FieldVecDot();
extern f32 FieldInvSqrt(f32);

typedef struct {
    f32 unk0;
    u8 pad4[0x4];
    f32 unk8;
} S2334B8_arg0;

void func_002334B8(S2334B8_arg0 *arg0) {
    f32 temp_f0;

    temp_f0 = -arg0->unk8;
    arg0->unk8 = arg0->unk0;
    arg0->unk0 = temp_f0;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S2334D0_arg0;

void func_002334D0(S2334D0_arg0 *arg0) {
    f32 temp_f0;
    temp_f0 = FieldInvSqrt(FieldVecDot(arg0, arg0));
    arg0->unk0 = (f32) ((arg0->unk0) * temp_f0);
    arg0->unk4 = (f32) ((arg0->unk4) * temp_f0);
    arg0->unk8 = (f32) ((arg0->unk8) * temp_f0);
}
