/* near: the disc keeps the upper half of the pool pointer's address in s0 across the call. */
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

extern CharacterPool *func_00208AE0(s32);
#define gCharacterPool (*(CharacterPool **) 0x2471C0)
#define gCharacters (*(Character **) 0x2471C8)

void func_001F5A20(void) {
    CharacterPool *pool = func_00208AE0(0x2C04);
    s32 i;

    gCharacterPool = pool;
    pool->capacity = 0x100;
    for (i = 0; i < pool->capacity; i++) {
        pool->slots[i].used = 0;
    }
    gCharacters = NULL;
}
