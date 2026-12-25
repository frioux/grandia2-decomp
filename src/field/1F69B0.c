#include "common.h"

void func_001F69B0(u8 *p) {
    *(s32 *)(p + -0x4) = 0;
}

typedef struct Character {
    s16 id;
    s8 group;
    s8 member;
    s8 state;
    u8 pad5[0x1F];
    struct Character *next;
} Character;

extern Character *D_002471C8;

/* sets the state of the characters with an id to 2 */
s32 func_001F69B8(s16 id) {
    Character *character = D_002471C8;

    if (character == NULL) {
        return 0;
    }
    if (character->id == id) {
        character->state = 2;
    }
    for (; character->next != NULL; character = character->next) {
        if (character->next->id == id) {
            character->next->state = 2;
            return 1;
        }
    }
    return 0;
}
