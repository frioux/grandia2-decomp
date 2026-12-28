#include "common.h"

void func_00292F90(void *arg0) {
    if (*(s32 *)((u8 *)(arg0) + 0) == 6) {
        func_00292F90(*(void **)((u8 *)(arg0) + 0x1C));
    }
    *(s32 *)((u8 *)(arg0) + 4) = 0;
}

typedef struct {
    s32 unk0;
    s32 window;
    s32 x;
    s32 y;
    s32 unk10[2];
    s32 *lines;
    s32 unk1C[7];
    s32 count;
    s32 shown;
} List;
typedef struct {
    s32 unk0[5];
    s32 rows;
    s32 unk18[6];
    List *list;
    s32 unk34[2];
    s32 top;
} View;
extern void func_00290318(s32, s32, s32, s32, s32);

void func_00292FD0(View *view) {
    List *list = view->list;
    s32 shown = list->shown;
    s32 rows = view->rows;
    s32 top = view->top;
    s32 i;

    if (shown != top) {
        s32 *lines = list->lines;

        for (i = 0; i < rows && i + shown < list->count; i++) {
            func_00290318(list->window, list->x, list->y + i, lines[top + i], 7);
        }
        list->shown = top;
    }
}

typedef struct Widget {
    s32 type;
    u8 unk4[0x14];
    s32 value;
    struct Widget *scroll;
    u8 unk20[4];
    s32 selected;
    s32 enabled;
    u8 unk2C[4];
    struct Widget *owner;
    u32 min;
    u32 max;
    s32 top;
} Widget;

extern void func_00292FD0();
extern Widget *func_00292EA8(s32, s32, s32, s32, s32, s32, s32, s32, void (*)());
extern Widget *func_00292BC8(s32, s32, s32, s32, s32, s32, s32, s32);

Widget *func_00293090(s32 x, s32 y, s32 width, s32 height, u32 min, s32 value, u32 max, s32 attr) {
    Widget *bar;
    Widget *list;

    bar = func_00292EA8(x, y + height, width, min, 1, 0, max - min, 0, func_00292FD0);
    list = func_00292BC8(x, y, width, height, min, 0, 0, attr);
    list->type = 6;
    list->value = value;
    list->selected = -1;
    list->min = min;
    list->max = max;
    list->top = 0;
    if (min < max) {
        bar->enabled = 1;
    } else {
        bar->enabled = 0;
    }
    list->scroll = bar;
    bar->owner = list;
    return list;
}
