#include "common.h"

typedef struct Character {
    u8 pad0[2];
    s8 group;
    s8 member;
    s8 state;
    u8 pad5[0x1F];
    struct Character *next;
} Character;
extern Character *D_002471C8;

s32 func_001F6A20(s32 group, s32 member) {
    Character *character;
    for (character = D_002471C8; character != ((void *) 0); character = character->next) {
        if ((character->group == group) && (character->member == member)) {
            character->state = 2;
        }
    }
    return 1;
}
