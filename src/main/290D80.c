#include "common.h"
/* G: 8 */

typedef struct {
    s32 unk0[3];
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Window;
typedef struct {
    u16 unk0[3];
    u16 buttons;
    u16 pad[4];
} Mouse;
extern Mouse D_003F9F20;
extern u16 D_003F9F28[];
extern Window *D_0040191C;
extern s32 D_00401A60;
extern s32 D_00401A64;
extern void func_00290D68(Window *);

void func_00290D80(s32 index, s32 arg, Window *w) {
    if ((D_003F9F28[0] & 1) && (D_0040191C == 0)) {
        if ((w->flags & 0x10) && (index == ((w->x + w->w) - 1))) {
            if (w->flags & 8) {
                w->flags &= ~8;
            } else {
                w->flags |= 8;
            }
        } else {
            D_00401A60 = index;
            D_00401A64 = arg;
            D_0040191C = w;
            func_00290D68(w);
        }
    }
}

void func_00290E00(Window *win, s32 x, s32 y) {
    s32 nx, ny;

    if ((win->flags & 5) != 4 || D_003F9F20.buttons == 0) {
        D_0040191C = 0;
        return;
    }
    if (D_00401A60 == x && D_00401A64 == y) {
        return;
    }
    nx = win->x + (x - D_00401A60);
    if (nx > 0 && (u32)(nx + win->w) < 0x50) {
        win->x = nx;
        D_00401A60 = x;
    }
    ny = win->y + (y - D_00401A64);
    if (ny >= 3 && (u32)(ny + win->h) < 0x1E) {
        win->y = ny;
        D_00401A64 = y;
    }
}
