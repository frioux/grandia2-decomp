/* The field menu's top level: a wheel of choices, kept at 0x237938. */
#ifndef FIELD_MENU_H
#define FIELD_MENU_H

#include "common.h"

typedef struct {
    s32 state;  /* 0x10 while the wheel is open */
    s32 unk4;
    s32 page;   /* which half of the wheel and which side of it, 0-3 */
    s32 choice; /* 0-7 */
    f32 x;
    f32 y;
    s32 unk18;
    s32 spin;  /* angle, 0x10000 to the turn */
    s32 base;  /* angle */
    s32 turn;  /* angle */
    s32 unk28; /* angle */
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} MenuWheel;

extern MenuWheel gMenuWheel;
extern const s8 gMenuWheelPages[]; /* by MenuWheel.choice */

#endif
