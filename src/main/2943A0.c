#include "common.h"

extern s32 func_00294258(s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_002943A0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    return func_00294258(a, b, c, d, e, f, 1, g);
}

s32 func_002943C0(s32 a, s32 b, s32 c, s32 d) {
    return func_00294258(0, a, b, c, 0, 0, 2, d);
}

typedef struct {
    u8 pad[0x20];
    s32 unk20;
    u8 pad24[8];
    s32 unk2C;
} S;
extern void func_00294100(s32, s32, s32, s32, s32, S *, s32);
void func_00294400(s32 a, S *s, s32 flags) {
    func_00294100(a, 0, 0, s->unk20, 1, s, s->unk2C | flags);
}

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} Parent;

typedef struct {
    u8 pad0[0x8];
    s32 *target;
    u8 padC[4];
    Parent *parent;
    s32 owner;
    s32 x;
    s32 y;
    u32 width;
    u8 pad24[8];
    s32 flags;
    u8 pad30[0x14];
    s32 buttons;
} Menu;

typedef struct {
    u8 pad0[8];
    u16 pressed;
} Pad;

extern Menu D_01144090[];
extern void func_00293C10(Menu *);
extern Pad D_003F9F20;
extern void func_00293DE8(Menu *);

void func_00294420(s32 a, s32 b, s32 owner) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (D_01144090[i].owner != 0 && D_01144090[i].owner == owner && (*D_01144090[i].target & 0x20)) {
            func_00293C10(&D_01144090[i]);
            break;
        }
    }
}

/* Open the menu belonging to a window when its button is pressed. */
void func_00294490(s32 x, s32 y, Parent *parent) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (D_01144090[i].owner != 0 && D_01144090[i].parent == parent && !(*D_01144090[i].target & 0x20)) {
            s32 kind = D_01144090[i].flags & 0xC;

            if ((kind == 4 && (D_003F9F20.pressed & 1)) || (kind == 8 && (D_003F9F20.pressed & 4)) || (kind == 0xC && (D_003F9F20.pressed & 2))) {
                Parent *p = D_01144090[i].parent;

                D_01144090[i].x = x - p->x - (D_01144090[i].width >> 1);
                D_01144090[i].y = y - p->y;
                D_01144090[i].buttons = D_003F9F20.pressed;
                func_00293DE8(&D_01144090[i]);
                return;
            }
        }
    }
}
