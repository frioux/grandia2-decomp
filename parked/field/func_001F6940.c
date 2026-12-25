/* the character pool's allocation; the disc walks two pointers through the slots. */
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

#define gCharacterPool (*(CharacterPool **) 0x2471C0)
extern u16 D_0023935C;

Character *func_001F6940(void) {
    CharacterPool *pool = gCharacterPool;
    s32 i;
//{
    CharacterSlot *slot = pool->slots;

    for (i = 0; i < pool->capacity; i++, slot++) {
        if (slot->used == 0) {
            slot->used = 1;
            slot->character.next = NULL;
            slot->character.id = D_0023935C++;
            return &slot->character;
        }
    }
//|

    for (i = 0; i < pool->capacity; i++) {
        CharacterSlot *slot = &pool->slots[i];

        if (slot->used == 0) {
            slot->used = 1;
            slot->character.next = NULL;
            slot->character.id = D_0023935C++;
            return &slot->character;
        }
    }
//}
    return NULL;
}
