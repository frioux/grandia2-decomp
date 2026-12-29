/* Creating debug widgets; list boxes and text boxes. */
#include "common.h"
#include "dbg.h"

/* seven or eight arguments */
extern u32 strlen(const char *);

DbgWidget *dbgButtonCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i) {
    DbgWidget *t = dbgWidgetCreate(a, b, c, d, e, f, g, i);

    t->line = h;
    t->type = 0;
    return t;
}

DbgWidget *dbgMenuButtonCreate(s32 a, s32 b, s32 c, s32 d, s32 e, DbgMenu *s) {
    DbgWidget *t = dbgWidgetCreate(a, b, c, d, e, (s32)s->title, 0, 0);

    s->dy = c;
    s->dx = b - 1;
    s->width = t->w + 2;
    s->height = t->h;
    dbgMenuAttach(a, b - 1, c, t->w + 2, t->h, s, 1);
    t->target = s;
    t->type = 1;
    return t;
}

DbgWidget *dbgToggleCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 on, s32 g) {
    DbgWidget *t = dbgWidgetCreate(a, b, c, d, e, g, 0);

    if (on != 0) {
        t->flags |= 6;
    }
    t->type = 2;
    t->line = 1;
    dbgWidgetMeasure(&t->w, &t->h, t);
    return t;
}

DbgWidget *dbgTextBoxCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, char *g, s32 h, s32 i) {
    DbgWidget *t;

    *g = 0;
    t = dbgWidgetCreate(a, b, c, d, e, (s32)g, 0, i);
    t->type = 3;
    t->line = f;
    t->max = h;
    t->min = 0;
    t->value = 0;
    return t;
}

void dbgLabelCreate(s32 a, s32 b, s32 c, s32 d) {
    dbgWidgetCreate(a, b, c, 0, 0, d, 0, 0)->type = 4;
}

DbgWidget *dbgSliderCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i) {
    DbgWidget *t;
    s32 x, y;

    if (e != 0) {
        x = 1;
        y = d;
    } else {
        x = d;
        y = 1;
    }
    t = dbgWidgetCreate(a, b, c, x, y, 0, 0, i);
    t->type = 5;
    {
        s32 flags = t->flags;

        t->flags = flags | 0x20;
        if (e != 0) {
            t->flags = flags | 0x30;
        }
    }
    t->min = f;
    t->max = g;
    t->value = h;
    return t;
}

s32 dbgWidgetsBusy(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgWidgets[i].window != 0 && (dbgWidgets[i].flags & 0x80)) {
            return 1;
        }
    }
    return 0;
}

void dbgWidgetDelete(void *arg0) {
    if (*(s32 *)((u8 *)(arg0) + 0) == 6) {
        dbgWidgetDelete(*(void **)((u8 *)(arg0) + 0x1C));
    }
    *(s32 *)((u8 *)(arg0) + 4) = 0;
}

/* A list's slider moved: redraw the rows it now shows. */
void dbgListBoxScroll(DbgWidget *slider) {
    DbgWidget *list = slider->target;
    s32 shown = list->value;
    s32 rows = slider->h;
    s32 top = slider->value;
    s32 i;

    if (shown != top) {
        s32 *lines = (s32 *)list->text;

        for (i = 0; i < rows && i + shown < list->max; i++) {
            dbgWindowPrint((s32)list->window, list->x, list->y + i, lines[top + i], 7);
        }
        list->value = top;
    }
}

DbgWidget *dbgListBoxCreate(s32 x, s32 y, s32 width, s32 height, u32 min, s32 value, u32 max, s32 attr) {
    DbgWidget *bar;
    DbgWidget *list;

    bar = dbgSliderCreate(x, y + height, width, min, 1, 0, max - min, 0, dbgListBoxScroll);
    list = dbgWidgetCreate(x, y, width, height, min, 0, 0, attr);
    list->type = 6;
    list->text = (char *)value;
    list->line = -1;
    list->min = min;
    list->max = max;
    list->value = 0;
    if (min < max) {
        bar->enabled = 1;
    } else {
        bar->enabled = 0;
    }
    bar->target = list;
    list->scroll = bar;
    return list;
}

/* Handle a key typed into a line of text. */
u8 dbgTextBoxKey(DbgWidget *w, u8 c) {
    s32 i;

    if ((u8)(c - 'a') < 26) {
        c -= 0x20;
    }
    if (c == 8 && w->value != 0) {
        w->value--;
        if (w->value < w->min) {
            w->min--;
        }
        for (i = 0; i < strlen((char *)w->text + w->value); i++) {
            u8 *at = w->text + w->value + i;
            *at = at[1];
        }
    } else if ((c == 4 || c == 0x7F) && ((u8 *)w->text)[w->value] != 0 && w->value < (s32)w->max) {
        for (i = 0; i < strlen((char *)w->text + w->value); i++) {
            u8 *at = w->text + w->value + i;
            *at = at[1];
        }
    } else if (c == 2 && w->value != 0) {
        w->value--;
        if (w->value < w->min) {
            w->min--;
        }
    } else if (c == 6 && ((u8 *)w->text)[w->value] != 0 && w->value < (s32)w->max) {
        w->value++;
    } else if (c == 0xB) {
        w->text[w->value] = 0;
    } else if (c == 5) {
        w->value = strlen((char *)w->text);
    } else if (c == 1) {
        w->min = 0;
        w->value = 0;
    }
    if (w->value < (s32)w->max && (u8)(c - 0x20) < 0x5F && strlen((char *)w->text) < w->max) {
        for (i = strlen((char *)w->text + w->value); i >= 0; i--) {
            u8 *t = w->text;

            (t + (i + w->value))[1] = (t + w->value)[i];
        }
        w->text[w->value] = c;
        w->value++;
    } else if (c == 0xD) {
        if (w->action != 0) {
            w->action(w);
        }
    } else {
        c = 0;
    }
    dbgWidgetDraw(w);
    return c;
}
