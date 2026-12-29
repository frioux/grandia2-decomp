#include "common.h"

void FldMoveCmdFree(u8 *p) {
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

extern Character *fldMoveCmdGlobalList;

/* sets the state of the characters with an id to 2 */
s32 FldMoveCmdGlobalCancel(s16 id) {
    Character *character = fldMoveCmdGlobalList;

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
