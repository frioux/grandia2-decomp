#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
} S211658;

extern f32 D_00248FBC;
extern f32 D_00248FC0;
extern f32 D_0024902C;
extern f32 D_00249030;
extern f32 func_002112B0(s32);
extern void func_00212358(S211658 *, f32);

void CamScrSetClip(S211658 *out, s32 axis, s32 value) {
    f32 v = func_002112B0(value);

    if (value == 0x7FFFFFFF) {
        return;
    }
    if (value == 0x7FFFFFFB) {
        switch (axis) {
        case 1:
            out->unk24 = D_00248FBC;
            break;
        case 2:
            out->unk28 = D_00248FC0;
            break;
        }
    } else if (value == 0x7FFFFFFA) {
        switch (axis) {
        case 1:
            out->unk24 = D_0024902C;
            break;
        case 2:
            out->unk28 = D_00249030;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            func_00212358(out, v);
            return;
        case 1:
            out->unk24 = -v;
            break;
        case 2:
            out->unk28 = -v;
            break;
        }
    }
}
