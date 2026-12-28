/* score 185: how the zeroed flag, the flag word and the timer are ordered. */
#include "common.h"

typedef struct {
    u8 unk0[0x10];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Box;

typedef struct Menu {
    s32 unk0;
    char **labels;
    s32 *flags;
    s32 count;
    Box *parent;
    Box *box;
    s32 dx;
    s32 dy;
    s32 w;
    s32 h;
    s32 unk28;
    s32 type;
    struct Menu **submenus;
    s32 unk34[2];
    s32 timer;
    s32 selected;
    u32 buttons;
} Menu;

extern s16 D_003F9F20[];
extern s32 D_00401928;
extern s32 D_00401960;
extern void func_00290D50(Box *);
extern void func_00293DE8(Menu *);
/* G: 8 */

void func_00293C10(Menu *m) {
    s32 row;
    s32 i;
    s32 n;

    if (D_00401960 == 0) {
        return;
    }
    if (((u16) D_003F9F20[2] & m->buttons) == 0) {
        n = m->selected;
        if (n >= 0 && !(m->flags[n] & 0x12)) {
            m->timer = 0x10;
            D_00401960 = 0;
            m->flags[n] |= 0x100;
            return;
        }
        if (D_00401960 != 0) {
            *m->flags &= ~0x20;
            func_00290D50(m->box);
        }
        return;
    }
    row = D_003F9F20[1] / D_00401928 - m->box->y;
    if (m->unk28 != 0) {
        row -= 2;
    }
    for (i = 0; i < m->count; i++) {
        m->flags[i] &= ~1;
    }
    n = m->selected;
    if (n >= 0 && n != row && (m->flags[n] & 0x10)) {
        Menu *sub = m->submenus[n];

        if (*sub->flags & 0x20) {
            *sub->flags &= ~0x20;
            func_00290D50(m->submenus[m->selected]->box);
        }
    }
    m->selected = row;
    if (row >= 0) {
        m->flags[row] |= 1;
        if (m->flags[row] & 0x10) {
            m->submenus[row]->buttons = m->buttons;
            func_00293DE8(m->submenus[row]);
        }
    }
}
