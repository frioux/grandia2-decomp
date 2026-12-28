/* score 1520: the two last calls of the switch are tail calls on the disc. */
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

typedef struct {
    u8 unk0[0x18];
    s32 dx;
    s32 dy;
    u32 w;
    u8 unk24[0x20];
    s32 unk44;
} Menu;

extern s16 D_003F9F22[];
extern s32 D_00401928;
extern s32 D_00401940;
extern void func_00293DE8(Menu *);
extern void func_002920F8(Widget *);
/* G: 8 */

void func_00292690(Widget *w) {
    s32 line;

    if (w->enabled == 0) {
        return;
    }
    if (w->type == 1) {
        Menu *menu = w->target;
        u32 small;
        u32 big;

        if (w->w < menu->w) {
            small = w->w >> 1;
            big = menu->w >> 1;
        } else {
            small = menu->w >> 1;
            big = w->w >> 1;
        }
        menu->dx = w->x + (small - big);
        menu->dy = w->y;
        menu->unk44 = 1;
        func_00293DE8(menu);
    } else if (w->type == 5) {
        func_002920F8(w);
    } else if (w->type == 6) {
        w->flags |= 0x80;
        line = D_003F9F22[0] / D_00401928 + w->top - w->window->y - w->y;
        if (w->line == line) {
            if (D_00401940 < 0x11) {
                D_00401940 = 0x11;
                if (w->action != 0) {
                    w->action(w);
                }
                return;
            }
        } else {
            w->line = line;
        }
        D_00401940 = 0;
    } else {
        w->flags = (w->flags | 0x80) ^ 2;
    }
}
