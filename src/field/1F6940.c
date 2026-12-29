#include "common.h"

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

extern CharacterPool *fldMoveCmdPool;
extern u16 fldMoveCmdNextId;

/* takes a free slot of the pool and gives the character the next id */
Character *FldMoveCmdAlloc(void) {
    s32 i;

    for (i = 0; i < fldMoveCmdPool->capacity; i++) {
        CharacterSlot *slot = &fldMoveCmdPool->slots[i];

        if (slot->used == 0) {
            Character *character;

            slot->character.next = NULL;
            slot->used = 1;
            character = &slot->character;
            character->id = fldMoveCmdNextId++;
            return &slot->character;
        }
    }
    return NULL;
}
