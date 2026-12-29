#include "common.h"

typedef struct {
    u8 pad0[2];
    u16 kind;
    s32 status;
    u8 pad8[0x2A];
    u16 flags;
    u8 pad34[0x20];
    f32 unk54;
    f32 unk58;
    s32 unk5C;
    f32 unk60;
} Model1CBBA0;

typedef struct {
    s16 unk0;
    u16 kind;
    s8 state;
    u8 unk5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 padB[5];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    void *unk20;
    Model1CBBA0 *model;
    void *unk28;
    void *unk2C;
} Obj1CBBA0;

extern void ObjSetMotionPartyModel(Model1CBBA0 *model, s32 arg1, f32 arg2);

void PartyMemberInit(Obj1CBBA0 *o, Model1CBBA0 *model) {
    o->state = 1;
    o->unk5 = 0;
    o->unkA = 0;
    o->unk14 = 0;
    o->unk18 = 0;
    o->unk1C = 0;
    o->unk10 = 0;
    model->unk54 = 0;
    o->model = model;
    o->unk6 = 0;
    o->unk20 = 0;
    o->unk2C = 0;
    o->unk28 = 0;
    model->unk5C = 0;
    o->unk0 = 0x14;
    o->unk8 = 0x48F;
    model->unk60 = model->unk58 = 90.0f;
    ObjSetMotionPartyModel(model, 1, model->unk54);
    model->flags = (model->flags & 0xFFE7) | 0x400;
    o->kind = model->kind;
    o->model->status &= ~2;
    o->model->status &= ~1;
}
