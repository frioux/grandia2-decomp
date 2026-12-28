#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
    u32 w;
    u32 h;
} Parent;

typedef struct Menu {
    u8 pad0[0x8];
    s32 *items;
    s32 count;
    u8 pad10[4];
    Parent *parent;
    s32 dx;
    s32 dy;
    s32 w;
    s32 h;
    s32 unk28;
    s32 type;
    struct Menu **submenus;
    void (*chosen)(struct Menu *);
    u8 pad38[4];
    s32 timer;
    s32 selected;
    s32 buttons;
} Menu;

typedef struct {
    s16 x;
    s16 y;
    u16 held;
    u16 unk6[4];
} Pad;

extern Menu D_01144090[];
extern void func_002934A8(Menu *);

void func_00293868(s32 owner) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if ((s32)D_01144090[i].parent == owner) {
            func_002934A8(&D_01144090[i]);
        }
    }
}

/* G: 8 */

extern Pad D_003F9F20;
extern s32 D_00401924;
extern s32 D_00401928;
extern s32 D_00401960;
extern s32 func_002902E8(s32, s32, u32, u32, s32, s32);
extern void func_00290D50(Parent *);
extern void func_00293DE8(Menu *);

/* Run the open menus: close one the pointer left, or finish a chosen entry. */
void func_002938D8(void) {
    s32 i;
    s32 j;

    if (D_00401960 != 0) {
        for (i = 0x7F; i >= 0; i--) {
            if (D_01144090[i].parent != 0 && (*D_01144090[i].items & 0x20)) {
                if (func_002902E8(0, 0, D_01144090[i].parent->w, D_01144090[i].parent->h,
                                  D_003F9F20.x / D_00401924 - D_01144090[i].parent->x,
                                  D_003F9F20.y / D_00401928 - D_01144090[i].parent->y) == 0) {
                    for (j = 0; j < D_01144090[i].count; j++) {
                        if (!((D_01144090[i].items[j] & 0x10) && D_01144090[i].selected == j)) {
                            D_01144090[i].items[j] &= ~1;
                        }
                    }
                    if (!(D_003F9F20.held & D_01144090[i].buttons)) {
                        *D_01144090[i].items &= ~0x20;
                        func_00290D50(D_01144090[i].parent);
                    }
                }
            }
        }
    } else {
        for (i = 0x7F; i >= 0; i--) {
            if (*D_01144090[i].items & 0x100) {
                if (D_01144090[i].timer & 2) {
                    D_01144090[i].items[D_01144090[i].selected] &= ~1;
                } else {
                    D_01144090[i].items[D_01144090[i].selected] |= 1;
                }
                if (--D_01144090[i].timer == 0) {
                    {
                        s32 v = *D_01144090[i].items & ~0x100;
                        *D_01144090[i].items = v & ~0x20;
                    }
                    if (D_01144090[i].items[D_01144090[i].selected] & 0xC0) {
                        if (D_01144090[i].items[D_01144090[i].selected] & 0x40) {
                            D_01144090[i].items[D_01144090[i].selected] &= ~0x40;
                            D_01144090[i].items[D_01144090[i].selected] |= 0x80;
                        } else {
                            D_01144090[i].items[D_01144090[i].selected] &= ~0x80;
                            D_01144090[i].items[D_01144090[i].selected] |= 0x40;
                        }
                    }
                    D_00401960 = 1;
                    func_00290D50(D_01144090[i].parent);
                    if (D_01144090[i].chosen != 0) {
                        D_01144090[i].chosen(&D_01144090[i]);
                    }
                }
                break;
            }
        }
    }
}

void func_00293C10(Menu *m) {
    s32 row;
    s32 i;
    s32 n;

    if (D_00401960 == 0) {
        return;
    }
    if ((D_003F9F20.held & m->buttons) == 0) {
        n = m->selected;
        if (n >= 0 && !(m->items[n] & 0x12)) {
            D_00401960 = 0;
            *m->items |= 0x100;
            m->timer = 0x10;
            return;
        }
        if (D_00401960 != 0) {
            *m->items &= ~0x20;
            func_00290D50(m->parent);
        }
        return;
    }
    row = D_003F9F20.y / D_00401928 - m->parent->y;
    if (m->unk28 != 0) {
        row -= 2;
    }
    for (i = 0; i < m->count; i++) {
        m->items[i] &= ~1;
    }
    n = m->selected;
    if (n >= 0 && n != row && (m->items[n] & 0x10)) {
        Menu *sub = m->submenus[n];

        if (*sub->items & 0x20) {
            *sub->items &= ~0x20;
            func_00290D50(m->submenus[m->selected]->parent);
        }
    }
    m->selected = row;
    if (row >= 0) {
        m->items[row] |= 1;
        if (m->items[row] & 0x10) {
            m->submenus[row]->buttons = m->buttons;
            func_00293DE8(m->submenus[row]);
        }
    }
}
