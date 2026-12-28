#include "common.h"

typedef struct {
    u8 unk0[0x10];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Box;

typedef struct {
    u8 unk0[8];
    s32 *flags;
    s32 count;
    Box *parent;
    Box *box;
    s32 dx;
    s32 dy;
    s32 w;
    s32 h;
    u8 unk28[0x18];
    s32 selected;
} Menu;

extern void func_00290D18(Box *);
extern s32 D_00401960;
/* G: 8 */

/* Put a menu's box beside its parent and show it. */
void func_00293DE8(Menu *menu) {
    Box *box;
    Box *parent;
    s32 i;
    s32 x;
    s32 y;

    if (D_00401960 == 0) {
        return;
    }
    for (i = 0; i < menu->count; i++) {
        menu->flags[i] &= ~1;
    }
    parent = menu->parent;
    box = menu->box;
    x = parent->x + menu->dx;
    y = parent->y + menu->dy;
    box->x = x;
    box->y = y;
    box->w = menu->w;
    box->h = menu->h;
    func_00290D18(box);
    *menu->flags |= 0x20;
    menu->selected = -1;
}
