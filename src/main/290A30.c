#include "common.h"
/* G: 8 */

typedef struct E {
    s32 next, prev, z, flags;
    s32 x, y, w, h;
    s32 title;
} E;
extern E dbgWindows[];
extern u8 D_00401920[];
extern s32 D_00401904, dbgCellWidth, dbgCellHeight;
extern s32 func_00290850(s32);
extern s32 func_002908C8(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00290318(E *, s32, s32, s32, s32);
extern void func_00293868(E *);
extern void func_00291E78(E *);

void func_00290A30(E *e) {
    if (e != dbgWindows) {
        D_00401904 = func_00290850(D_00401904);
        if (e->title != 0) {
            D_00401904 = func_002908C8(D_00401904, e->x * dbgCellWidth, e->y * dbgCellHeight - dbgCellHeight, e->w * dbgCellWidth, dbgCellHeight, 0, 0xAA, 0x78);
        }
        if (!(e->flags & 8)) {
            D_00401904 = func_002908C8(D_00401904, e->x * dbgCellWidth, e->y * dbgCellHeight, e->w * dbgCellWidth, e->h * dbgCellHeight, 0, 0x3C, 0xAA);
        }
    }
    if (e->title != 0) {
        func_00290318(e, 0, -1, e->title, 7);
        if (e->flags & 0x10) {
            func_00290318(e, e->w - 1, -1, (s32)D_00401920, 7);
        }
    }
    if (!(e->flags & 8)) {
        func_00293868(e);
        func_00291E78(e);
    }
}
