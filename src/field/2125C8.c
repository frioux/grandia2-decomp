#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    u8 pad20[4];
    f32 unk24;
    f32 unk28;
    u8 pad2C[0x18];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    s32 unk54;
    s32 unk58;
    f32 unk5C;
} S239DB8;

extern S239DB8 D_00239DB8;
extern S239DB8 D_248F98;
extern S239DB8 D_249008;

void func_002125C8(s32 arg0) {
    S239DB8 *dst;

    switch (arg0) {
    case 0:
        dst = &D_248F98;
        break;
    case 1:
        dst = &D_249008;
        break;
    default:
        return;
    }
    dst->unk44 = D_00239DB8.unk44;
    dst->unk54 = D_00239DB8.unk54;
    dst->unk48 = D_00239DB8.unk48;
    dst->unk58 = D_00239DB8.unk58;
    dst->unk4C = D_00239DB8.unk4C;
    dst->unk1C = D_00239DB8.unk1C;
    dst->unk50 = D_00239DB8.unk50;
    dst->unk5C = D_00239DB8.unk5C;
    dst->unk24 = D_00239DB8.unk24;
    dst->unk28 = D_00239DB8.unk28;
}
