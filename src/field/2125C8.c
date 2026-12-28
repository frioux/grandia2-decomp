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

extern S239DB8 camField;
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
    dst->unk44 = camField.unk44;
    dst->unk54 = camField.unk54;
    dst->unk48 = camField.unk48;
    dst->unk58 = camField.unk58;
    dst->unk4C = camField.unk4C;
    dst->unk1C = camField.unk1C;
    dst->unk50 = camField.unk50;
    dst->unk5C = camField.unk5C;
    dst->unk24 = camField.unk24;
    dst->unk28 = camField.unk28;
}
