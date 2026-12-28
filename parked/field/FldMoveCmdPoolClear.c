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

extern CharacterPool *fldMoveCmdPool;
extern s32 fldMoveCmdGlobalList;
extern s32 gFieldTalkActor;

/* drops every character, keeping the pool */
void FldMoveCmdPoolClear(void) {
    s32 i;

    gFieldTalkActor = 0;
    for (i = 0; i < fldMoveCmdPool->capacity; i++) {
        fldMoveCmdPool->slots[i].used = 0;
    }
    fldMoveCmdGlobalList = 0;
}
