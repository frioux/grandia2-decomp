/* near: the empty-pool path stores before jr on the disc, ours in its slot. */
#include "common.h"

typedef struct {
    s32 used;
    u8 pad4[0x28];
} CharacterSlot;

typedef struct {
    s32 capacity;
    CharacterSlot slots[1];
} CharacterPool;

extern CharacterPool *D_002471C0;
extern s32 D_002471C8;
extern s32 gFieldTalkActor;

/* drops every character, keeping the pool */
void func_001F5A88(void) {
    s32 i;

    gFieldTalkActor = 0;
    for (i = 0; i < D_002471C0->capacity; i++) {
        D_002471C0->slots[i].used = 0;
    }
    D_002471C8 = 0;
}
