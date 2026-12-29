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
extern s32 dbgPointInRect(s32, s32, u32, u32, s32, s32);
extern s32 dbgTextBoxKey(Widget *, u8);
extern u16 dbgPointerPressed[];
extern void dbgWidgetRelease(Widget *);
extern void dbgWidgetPress(Widget *);
/* G: 8 */

s32 dbgWidgetsKey(u8 key, Window *window) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && dbgWidgets[i].type == 3 && dbgWidgets[i].enabled != 0) {
            if (dbgWidgets[i].line != 0 || dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h, dbgPointer[0] / dbgCellWidth - window->x, dbgPointer[1] / dbgCellHeight - window->y) != 0) {
                dbgWidgets[i].flags |= 0x20;
                if (key != 0) {
                    return dbgTextBoxKey(&dbgWidgets[i], key);
                }
                break;
            }
        }
    }
    return 0;
}

s32 dbgWidgetsPointer(s32 px, s32 py, Window *window) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && (dbgWidgets[i].flags & 0x80)) {
            if (dbgWidgets[i].type != 5 && dbgWidgets[i].type != 6) {
                dbgWidgetRelease(&dbgWidgets[i]);
            }
            return 0;
        }
    }
    if (dbgPointerPressed[0] & 1) {
        for (i = 0x7F; i >= 0; i--) {
            if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && dbgWidgets[i].type != 4) {
                if (dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h, px - window->x, py - window->y)) {
                    dbgWidgetPress(&dbgWidgets[i]);
                    return 0;
                }
            }
        }
    }
    return 1;
}
