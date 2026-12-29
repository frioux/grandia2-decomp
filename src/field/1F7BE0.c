#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct Character {
    s16 id;
    s8 group;
    s8 member;
    s8 state;
    s8 unk5;
    s16 unk6;
    u8 pad8[4];
    Vec position;
    f32 unk18;
} Character;
extern Character *FldMoveCmdAlloc(void);
extern void FldMoveCmdGlobalAppend(Character *);

s16 FldMoveCmdGlobalAdd23(void) {
    Character *character = FldMoveCmdAlloc();

    character->state = 0;
    character->unk5 = 0;
    character->unk6 = 0;
    character->group = 2;
    character->member = 3;
    FldMoveCmdGlobalAppend(character);
    return character->id;
}

s16 FldMoveCmdGlobalAdd31(f32 *position, f32 arg1) {
    Character *character = FldMoveCmdAlloc();
    character->group = 3;
    character->state = 0;
    character->member = 1;
    character->unk5 = 0;
    character->position.x = *(position++);
    character->position.y = *position;
    character->position.z = position[1];
    character->unk18 = arg1;
    FldMoveCmdGlobalAppend(character);
    return character->id;
}
