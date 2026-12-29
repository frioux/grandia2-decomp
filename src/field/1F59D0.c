#include "common.h"

void ChrObjSetFlagsMoveCmd(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) & (~arg1));
}

void ChrObjSetFlags2MoveCmd(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) & (~arg1));
}

typedef struct Character {
    s16 id;
    s8 group;
    s8 member;
    s8 state;
    u8 pad5[0x1F];
    struct Character *next;
} Character;

typedef struct {
    s32 used;
    Character character;
} CharacterSlot;

typedef struct {
    s32 capacity;
    CharacterSlot slots[1];
} CharacterPool;

extern CharacterPool *FieldStaticAlloc32(s32);
extern CharacterPool *fldMoveCmdPool;
extern Character *fldMoveCmdGlobalList;

/* empties the character pool and the character list */
void FldMoveCmdPoolInit(void) {
    CharacterPool *pool;
    s32 i;

    fldMoveCmdPool = pool = FieldStaticAlloc32(0x2C04);
    fldMoveCmdPool->capacity = 0x100;
    for (i = 0; i < fldMoveCmdPool->capacity; i++) {
        fldMoveCmdPool->slots[i].used = 0;
    }
    fldMoveCmdGlobalList = NULL;
}
