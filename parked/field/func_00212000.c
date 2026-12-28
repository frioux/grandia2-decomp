#include "common.h"

typedef struct {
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

typedef struct {
    s32 unk0;
    s32 from;
    s32 to;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} S212000In;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} S212000Src;

extern f32 func_002112B0(s32);

void func_00212000(S212000 *out, S212000In *in, S212000Src *src) {
    if (in->from == 0x7FFFFFFF) {
        out->from = src->unk20 * 360.0 / 65536.0;
    } else {
        out->from = func_002112B0(in->from);
    }
    out->to = func_002112B0(in->to);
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
