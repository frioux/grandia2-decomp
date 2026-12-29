/* score 300: the disc loads the next field through another copy of the address. */
#include "common.h"
#pragma oldas

typedef struct {
    s32 unk0;
    s32 next;
    s32 z;
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 title;
} Window;

extern Window dbgWindows[];
extern s16 dbgPointer[];
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern u8 D_00401910;
extern Window *D_0040191C;
extern s32 func_002902E8(s32, s32, u32, u32, s32, s32);
extern void func_00290D80(s32, s32, Window *);
extern void func_00290E00(Window *, s32, s32);
extern s32 func_00292918(s32, s32, Window *);
extern void func_002927C8(u8, Window *);
extern void func_00294420(s32, s32, Window *);
extern void func_00294490(s32, s32, Window *);
/* G: 8 */

/* Give the pointer and the keys to the topmost window that wants them. */
void func_00290EB0(void) {
    s32 i;
    s32 next;
    s32 hit;

    i = 1;
    if (D_0040191C != 0) {
        if (!((u16) dbgPointer[2] & 1)) {
            D_0040191C = 0;
        } else {
            func_00290E00(D_0040191C, dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight);
            return;
        }
        D_0040191C = 0;
    }
    do {
        Window *w = &dbgWindows[i];

        next = w->next;
        if ((w->flags & 5) == 4) {
            w->flags |= 2;
            if (!(w->flags & 8)) {
                if (func_002902E8(w->x, w->y, w->w, w->h, dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight) != 0) {
                    hit = func_00292918(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    func_00294420(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    if (hit != 0 && (u16) dbgPointer[4] != 0) {
                        func_00294490(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    }
                    func_002927C8(D_00401910, w);
                    return;
                }
            }
            if (w->title != 0) {
                if (func_002902E8(w->x, w->y - 1, w->w, 1, dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight) != 0) {
                    func_00290D80(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    return;
                }
            }
            w->flags &= ~2;
        }
        i = next;
    } while (next != -1);
}
