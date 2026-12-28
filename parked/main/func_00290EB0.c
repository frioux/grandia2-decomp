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

extern Window D_011415D0[];
extern s16 D_003F9F20[];
extern s32 D_00401924;
extern s32 D_00401928;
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
        if (!((u16) D_003F9F20[2] & 1)) {
            D_0040191C = 0;
        } else {
            func_00290E00(D_0040191C, D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928);
            return;
        }
        D_0040191C = 0;
    }
    do {
        Window *w = &D_011415D0[i];

        next = w->next;
        if ((w->flags & 5) == 4) {
            w->flags |= 2;
            if (!(w->flags & 8)) {
                if (func_002902E8(w->x, w->y, w->w, w->h, D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928) != 0) {
                    hit = func_00292918(D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928, w);
                    func_00294420(D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928, w);
                    if (hit != 0 && (u16) D_003F9F20[4] != 0) {
                        func_00294490(D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928, w);
                    }
                    func_002927C8(D_00401910, w);
                    return;
                }
            }
            if (w->title != 0) {
                if (func_002902E8(w->x, w->y - 1, w->w, 1, D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928) != 0) {
                    func_00290D80(D_003F9F20[0] / D_00401924, D_003F9F20[1] / D_00401928, w);
                    return;
                }
            }
            w->flags &= ~2;
        }
        i = next;
    } while (next != -1);
}
