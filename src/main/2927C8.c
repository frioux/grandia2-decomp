#include "common.h"

typedef struct {
    s32 unk0[4];
    s32 x;
    s32 y;
} Window;

typedef struct Widget {
    s32 type;
    Window *window;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    char *text;
    struct Image *image;
    s32 flags;
    s32 line;
    s32 enabled;
    void (*action)(struct Widget *);
    void *target;
    s32 unk34[2];
    s32 top;
} Widget;

extern Widget dbgWidgets[];
extern s16 dbgPointer[];
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern s32 func_002902E8(s32, s32, u32, u32, s32, s32);
extern s32 func_002931A8(Widget *, u8);
extern u16 D_003F9F28[];
extern void func_002925B0(Widget *);
extern void func_00292690(Widget *);
/* G: 8 */

s32 func_002927C8(u8 key, Window *window) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && dbgWidgets[i].type == 3 && dbgWidgets[i].enabled != 0) {
            if (dbgWidgets[i].line != 0 || func_002902E8(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h, dbgPointer[0] / dbgCellWidth - window->x, dbgPointer[1] / dbgCellHeight - window->y) != 0) {
                dbgWidgets[i].flags |= 0x20;
                if (key != 0) {
                    return func_002931A8(&dbgWidgets[i], key);
                }
                break;
            }
        }
    }
    return 0;
}

s32 func_00292918(s32 px, s32 py, Window *window) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && (dbgWidgets[i].flags & 0x80)) {
            if (dbgWidgets[i].type != 5 && dbgWidgets[i].type != 6) {
                func_002925B0(&dbgWidgets[i]);
            }
            return 0;
        }
    }
    if (D_003F9F28[0] & 1) {
        for (i = 0x7F; i >= 0; i--) {
            if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && dbgWidgets[i].type != 4) {
                if (func_002902E8(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h, px - window->x, py - window->y)) {
                    func_00292690(&dbgWidgets[i]);
                    return 0;
                }
            }
        }
    }
    return 1;
}
