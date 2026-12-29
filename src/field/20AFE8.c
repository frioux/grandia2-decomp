#include "common.h"

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} S20AFE8_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S20AFE8_arg1;

void ChrObjGetPositionRoster(S20AFE8_arg0 *arg0, S20AFE8_arg1 *arg1) {
    arg1->unk0 = arg0->unkC;
    arg1->unk4 = arg0->unk10;
    arg1->unk8 = arg0->unk14;
}

void ChrObjGetPositionXYZParty(S20AFE8_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unkC;
    *arg2 = arg0->unk10;
    *arg3 = arg0->unk14;
}
