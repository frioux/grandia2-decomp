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

extern Widget D_01142090[];
extern s16 D_003F9F20[];
extern s32 D_00401924;
extern s32 D_00401928;
extern s32 func_002902E8(s32, s32, u32, u32, s32, s32);
extern s32 func_002931A8(Widget *, u8);
extern u16 D_003F9F28[];
extern void func_002925B0(Widget *);
extern void func_00292690(Widget *);
/* G: 8 */

s32 func_002927C8(u8 key, Window *window) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (D_01142090[i].window != 0 && D_01142090[i].window == window && D_01142090[i].type == 3 && D_01142090[i].enabled != 0) {
            if (D_01142090[i].line != 0 || func_002902E8(D_01142090[i].x, D_01142090[i].y, D_01142090[i].w, D_01142090[i].h, D_003F9F20[0] / D_00401924 - window->x, D_003F9F20[1] / D_00401928 - window->y) != 0) {
                D_01142090[i].flags |= 0x20;
                if (key != 0) {
                    return func_002931A8(&D_01142090[i], key);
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
        if (D_01142090[i].window != 0 && D_01142090[i].window == window && (D_01142090[i].flags & 0x80)) {
            if (D_01142090[i].type != 5 && D_01142090[i].type != 6) {
                func_002925B0(&D_01142090[i]);
            }
            return 0;
        }
    }
    if (D_003F9F28[0] & 1) {
        for (i = 0x7F; i >= 0; i--) {
            if (D_01142090[i].window != 0 && D_01142090[i].window == window && D_01142090[i].type != 4) {
                if (func_002902E8(D_01142090[i].x, D_01142090[i].y, D_01142090[i].w, D_01142090[i].h, px - window->x, py - window->y)) {
                    func_00292690(&D_01142090[i]);
                    return 0;
                }
            }
        }
    }
    return 1;
}
