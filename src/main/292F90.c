#include "common.h"

void dbgWidgetDelete(void *arg0) {
    if (*(s32 *)((u8 *)(arg0) + 0) == 6) {
        dbgWidgetDelete(*(void **)((u8 *)(arg0) + 0x1C));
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
extern void dbgWindowPrint(s32, s32, s32, s32, s32);

void dbgListBoxScroll(View *view) {
    List *list = view->list;
    s32 shown = list->shown;
    s32 rows = view->rows;
    s32 top = view->top;
    s32 i;

    if (shown != top) {
        s32 *lines = list->lines;

        for (i = 0; i < rows && i + shown < list->count; i++) {
            dbgWindowPrint(list->window, list->x, list->y + i, lines[top + i], 7);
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

extern void dbgListBoxScroll();
extern Widget *dbgSliderCreate(s32, s32, s32, s32, s32, s32, s32, s32, void (*)());
extern Widget *dbgWidgetCreate(s32, s32, s32, s32, s32, s32, s32, s32);

Widget *dbgListBoxCreate(s32 x, s32 y, s32 width, s32 height, u32 min, s32 value, u32 max, s32 attr) {
    Widget *bar;
    Widget *list;

    bar = dbgSliderCreate(x, y + height, width, min, 1, 0, max - min, 0, dbgListBoxScroll);
    list = dbgWidgetCreate(x, y, width, height, min, 0, 0, attr);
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

typedef struct Text {
    u8 pad0[0x18];
    u8 *text;
    u8 pad1C[0x10];
    void (*enter)(struct Text *);
    s32 unk30;
    s32 scroll;
    u32 max;
    s32 cursor;
} Text;

extern u32 strlen(const char *);
extern void dbgWidgetDraw(Text *);

/* Handle a key typed into a line of text. */
u8 dbgTextBoxKey(Text *w, u8 c) {
    s32 i;

    if ((u8)(c - 'a') < 26) {
        c -= 0x20;
    }
    if (c == 8 && w->cursor != 0) {
        w->cursor--;
        if (w->cursor < w->scroll) {
            w->scroll--;
        }
        for (i = 0; i < strlen((char *)w->text + w->cursor); i++) {
            u8 *at = w->text + w->cursor + i;
            *at = at[1];
        }
    } else if ((c == 4 || c == 0x7F) && w->text[w->cursor] != 0 && w->cursor < (s32)w->max) {
        for (i = 0; i < strlen((char *)w->text + w->cursor); i++) {
            u8 *at = w->text + w->cursor + i;
            *at = at[1];
        }
    } else if (c == 2 && w->cursor != 0) {
        w->cursor--;
        if (w->cursor < w->scroll) {
            w->scroll--;
        }
    } else if (c == 6 && w->text[w->cursor] != 0 && w->cursor < (s32)w->max) {
        w->cursor++;
    } else if (c == 0xB) {
        w->text[w->cursor] = 0;
    } else if (c == 5) {
        w->cursor = strlen((char *)w->text);
    } else if (c == 1) {
        w->scroll = 0;
        w->cursor = 0;
    }
    if (w->cursor < (s32)w->max && (u8)(c - 0x20) < 0x5F && strlen((char *)w->text) < w->max) {
        for (i = strlen((char *)w->text + w->cursor); i >= 0; i--) {
            u8 *t = w->text;

            (t + (i + w->cursor))[1] = (t + w->cursor)[i];
        }
        w->text[w->cursor] = c;
        w->cursor++;
    } else if (c == 0xD) {
        if (w->enter != 0) {
            w->enter(w);
        }
    } else {
        c = 0;
    }
    dbgWidgetDraw(w);
    return c;
}
