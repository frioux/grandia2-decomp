#include "common.h"

/* one word and three floats: stores of the two kinds may pass each other */
typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} AnimMotion;

typedef struct {
    u8 pad0[0x100];
    AnimMotion motion;
} AnimBlock;

typedef struct {
    u8 pad0[0xC];
    AnimBlock *block;
    AnimMotion *motion;
} Animation;

typedef struct {
    u8 pad0[0x3C];
    Animation *animation;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} PartySlot;

extern PartySlot *PartyGetMemberById(s32);

void FieldPartyMotionsReset(void) {
    s32 i;

    for (i = 1; i < 10; i++) {
        PartySlot *slot = PartyGetMemberById(i);

        if (slot != NULL) {
            Animation *animation = slot->model->animation;
            AnimMotion *motion = &animation->block->motion;

            motion->unk0 = 0;
            motion->unk4 = 0;
            motion->unk8 = 0;
            motion->unkC = 0;
            motion = animation->motion;
            motion->unk0 = 0;
            motion->unk4 = 0;
            motion->unk8 = 0;
            motion->unkC = 0;
        }
    }
}
