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

extern CharacterPool *D_002471C0;
extern u16 D_0023935C;

/* takes a free slot of the pool and gives the character the next id */
Character *func_001F6940(void) {
    s32 i;

    for (i = 0; i < D_002471C0->capacity; i++) {
        CharacterSlot *slot = &D_002471C0->slots[i];

        if (slot->used == 0) {
            Character *character;

            slot->character.next = NULL;
            slot->used = 1;
            character = &slot->character;
            character->id = D_0023935C++;
            return &slot->character;
        }
    }
    return NULL;
}
