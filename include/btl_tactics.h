/* The tactics menu: how each member fights on their own, and the camera
 * (src/battle/tactics_menu.c). */
#ifndef BTL_TACTICS_H
#define BTL_TACTICS_H

#include "common.h"
#include "btl_panel.h"

typedef struct {
    u32 state;              /* of the menu window: 0x10 up it is on screen */
    s32 time;
    s32 listState;          /* +0x8: of the list of tactics, 0xFF when gone */
    s32 listTime;
    s32 result;             /* +0x10: 1 kept, -1 cancelled */
    s32 row;
    s32 cursor;             /* +0x18: in the list */
    s32 open;               /* +0x1C: the rows of the members unfolding */
    s32 openTime;
    s32 rows;               /* +0x24: members */
    s32 values[5];          /* +0x28: tactics of the members, then of all */
    f32 fade[4];            /* +0x3C */
    Panel panel;            /* +0x4C */
    Panel list;             /* +0x78 */
} TacticsMenu;

extern TacticsMenu *menuTactics;

#endif
