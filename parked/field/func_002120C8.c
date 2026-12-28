#include "common.h"

typedef struct  {
    f32 from;
    f32 to;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 delta;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} S212000;
typedef struct  {
    s32 unk0;
    s32 from;
    s32 to;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} S212000In;
typedef struct  {
    u8 pad0[0x50];
    f32 unk50;
} S212000Src;
extern f32 func_002112B0(s32);
extern f32 D_00248FE8;
extern f32 D_00249058;

void func_002120C8(S212000 *out, S212000In *in, S212000Src *src) {
    s32 temp_new;
    temp_new = in->from;
    out->from = (temp_new == 0x7FFFFFFF) ? (src->unk50) : (func_002112B0(temp_new));
    if (in->to == 0x7FFFFFFB) {
        out->to = D_00248FE8;
    } else
        if (in->to == 0x7FFFFFFA) {
        out->to = D_00249058;
    } else {
        out->to = func_002112B0(in->to);
    }
    out->unk8 = in->unkC;
//P
    out->delta = out->to - out->from;
    out->unk24 = 0;
    out->unkC = in->unk10;
    out->unk10 = in->unk14;
    out->unk20 = 1;
    out->unk18 = 1;
    out->unk1C = 0;
//E
}
