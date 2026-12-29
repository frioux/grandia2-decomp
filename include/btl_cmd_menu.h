/* The command menu of the party member whose turn it is: the wheel of
 * commands and the choice of a target (src/battle/target_menu.c,
 * cmd_menu.c, cmd_wheel.c, target_marks.c). */
#ifndef BTL_CMD_MENU_H
#define BTL_CMD_MENU_H

#include "common.h"
#include "btl_actor.h"

/* CmdMenu.state: what the menu is doing */
#define CMD_CLOSE 0
#define CMD_WHEEL 0x10          /* picking from the wheel */
#define CMD_LIST_SKILL 0x22     /* picking from a list */
#define CMD_LIST_ITEM 0x23
#define CMD_TACTICS 0x26
#define CMD_AIM_COMBO 0x40      /* picking a target for ... */
#define CMD_AIM_CRITICAL 0x41
#define CMD_AIM_ITEM 0x42
#define CMD_AIM_SKILL 0x43
#define CMD_MOVE 0x45           /* picking a place to go */

typedef struct {
    f32 x;
    f32 y;
} CmdPoint;

typedef struct {
    f32 x;
    f32 z;
} CmdSpot;

/* the marks on the field around what is aimed at */
typedef struct {
    s32 phase;                  /* 0 off, 1 growing, 2 settling, 3 steady, 4 fading */
    f32 *focus;                 /* the position aimed at */
    s32 radius;
    f32 zoom;
    f32 alpha;
} TargetRing;

typedef struct {
    s32 state;                  /* +0x0 CMD_* */
    s32 time;
    s32 page;                   /* +0x8 which of the wheel's four pages */
    s32 choice;                 /* 0 to 7 */
    CmdPoint cursor;            /* +0x10 */
    Actor *actor;               /* +0x18 whose command this is */
    s32 pageTurn;               /* +0x1C what is left to turn of the pages */
    s32 pageAngle;              /* +0x20 */
    s32 wheelTurn;              /* +0x24 what is left to turn of the wheel */
    s32 wheelAngle;             /* +0x28 */
    f32 scroll;                 /* +0x2C */
    f32 x;                      /* +0x30 */
    f32 y;
    s32 noEscape;               /* +0x38 */
    s32 view;                   /* +0x3C camera shot asked for */
    s32 targetCursor;           /* +0x40 */
    s32 targets[12];            /* +0x44 units that may be aimed at */
    s32 targetCount;            /* +0x74: 13 is the party, 14 all of a side */
    TargetRing ring;            /* +0x78 */
    s32 areaKind;               /* +0x8C */
    CmdSpot spots[5];           /* +0x90 places that may be moved to */
    s32 spot;                   /* +0xB8 */
    s32 cost;                   /* +0xBC: of the command pointed at */
    CmdPoint mark;              /* +0xC0 */
    s32 unitChoice[12];         /* +0xC8: per unit, what its caption shows */
} CmdMenu;

extern CmdMenu *btlTargetMenu;

#endif
