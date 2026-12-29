/* score 20 - one zero store order differs */
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Vector;
typedef struct  {
    u8 pad0[0x100];
    Vector extra;
} Block;
typedef struct  {
    u8 pad0[0xC];
    Block *block;
    Vector *vector;
} Animation;
typedef struct  {
    u8 pad0[0x3C];
    Animation *animation;
} Model;
typedef struct  {
    u8 pad0[0x24];
    Model *model;
} Slot;
extern Slot *PartyGetMemberById(s32);

void FieldPartyMotionsReset(void) {
    s32 i;
    for (i = 1; i < 10; i++) {
        Slot *slot = PartyGetMemberById(i);
        if (slot != 0) {
            Animation *animation = slot->model->animation;
            Vector *extra = &animation->block->extra;
            extra->unkC = 0;
            extra->unk0 = 0;
            extra->unk8 = 0;
            extra->unk4 = 0;
            extra = animation->vector;
            extra->unk0 = 0;
            extra->unk4 = 0;
            extra->unk8 = 0;
            extra->unkC = 0;
        }
    }
}
