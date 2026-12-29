/* The field menu: its wheel of choices, kept at 0x237938, and what the pages
 * hand to the shared drawing functions. */
#ifndef FIELD_MENU_H
#define FIELD_MENU_H

#include "common.h"

typedef struct {
    s32 state;  /* 0x10 while the wheel is open */
    s32 frames; /* since it opened, until it has dropped into view */
    s32 page;   /* which half of the wheel and which side of it, 0-3 */
    s32 choice; /* 0-7 */
    f32 x;
    f32 y;
    s32 unk18;
    s32 spin;  /* angle, 0x10000 to the turn */
    s32 base;  /* angle */
    s32 turn;  /* angle */
    s32 angle;
    f32 pulse;   /* the chosen icon's swelling, 0 to 0.8; below 0 it waits */
    f32 centreX; /* where the wheel is */
    f32 centreY;
} MenuWheel;

/* where MenuDrawMemberFace and the skill rows draw */
typedef struct {
    f32 x;
    f32 y;
    u16 name; /* which line of the menu's text a row is */
    s16 mode; /* faces: -1 no icon, 0 above, 1 to the right */
    s16 mark; /* a row's mark, 0xFF for none */
} MenuPlace;

/* how MenuDrawNumberEx draws a number */
typedef struct {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix; /* 0 none, 1 an arrow up, 2 an arrow down */
} MenuNumber;

extern MenuWheel gMenuWheel;

/* the tutorial's pointers: one stands at a place of a page, or at a choice of
 * the wheel */
typedef struct {
    u16 kind; /* which way it points; 0xFFFF for none */
    u16 x;
    u16 y;
    s8 bob; /* 0: up and down; 1: side to side */
    s8 unk7;
    s8 unk8; /* 0: shown on the wheel */
    u8 pad9;
    s16 choice; /* the wheel's */
    s8 always;
    u8 unkD;
    s16 event; /* the page it shows on */
    s16 value;
} MenuPointer;

extern MenuPointer gMenuTutorialArrows[8];
extern const s8 gMenuWheelPages[]; /* by MenuWheel.choice */

#endif
