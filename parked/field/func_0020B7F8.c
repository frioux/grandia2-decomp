/* score 290 - same size, register allocation and instruction order differ */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Vector;

typedef struct {
    u8 pad0[0x100];
    Vector extra;
} Block;

typedef struct {
    u8 pad0[0xC];
    Block *block;
    Vector *vector;
} Animation;

typedef struct {
    u8 pad0[0x3C];
    Animation *animation;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} Slot;

extern Slot *func_0020D248(s32);

/* clears the motion of the nine field slots */
void func_0020B7F8(void) {
    s32 i;

    for (i = 1; i < 10; i++) {
        Slot *slot = func_0020D248(i);

        if (slot != 0) {
            Animation *animation = slot->model->animation;
            Vector *extra = &animation->block->extra;
            Vector *vector;

            extra->unk0 = 0;
            extra->unkC = 0;
            extra->unk4 = 0;
            extra->unk8 = 0;
            vector = animation->vector;
            vector->unkC = 0;
            vector->unk0 = 0;
            vector->unk4 = 0;
            vector->unk8 = 0;
        }
    }
}
