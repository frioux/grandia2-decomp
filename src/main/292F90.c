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
