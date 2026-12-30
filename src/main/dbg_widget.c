/* Debug widgets: drawing them and their reaction to the pointer and keys. */
#include "common.h"
#include "dbg.h"

/* G: 8 */

#define ROUND(v) ((v) >= 0.0f ? (v) + 0.5f : (v) - 0.5f)

extern u32 strlen(const char *);
extern char *D_0040194C;
extern char D_00401950[];

void dbgWidgetsInit(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        dbgWidgets[i].window = 0;
    }
}

/* Draw a widget by its type: 5 slider, 1 label with changing text, 3 text box,
 * 6 list, 2 toggle, others text. */
void dbgWidgetDraw(DbgWidget *w) {
    char line[0x100];
    char box[0x60];
    s32 x = w->x;
    s32 y = w->y;
    u32 width = w->w;
    char *knob = D_00401950;
    s32 range, off, pos;
    f32 at;
    u32 i;

    if (w->flags & 0x100) {
        return;
    }
    if (w->type == 5) {
        if (w->flags & 0x10) {
            D_00401950[0] = '-';
            line[0] = 'I';
            line[1] = 0;
            for (i = 0; i < w->h; i++) {
                dbgWindowPrint(w->window, x, y + i, line, 7);
            }
            if (w->enabled) {
                range = w->max - w->min;
                off = w->value - w->min;
                at = (f32)off / range;
                pos = ROUND(at * (w->h - 1));
                if (w->flags & 2) {
                    dbgWindowPrint(w->window, x, y + pos, knob, 0xD);
                } else {
                    dbgWindowPrint(w->window, x, y + pos, knob, 0xF);
                }
            }
        } else {
            for (i = 0; i < width; i++) {
                line[i] = '=';
            }
            line[i] = 0;
            dbgWindowPrint(w->window, x, y, line, 7);
            if (w->enabled) {
                range = w->max - w->min;
                off = w->value - w->min;
                at = (f32)off / range;
                pos = ROUND(at * (width - 1));
                if (w->flags & 2) {
                    dbgWindowPrint(w->window, x + pos, y, knob, 0xD);
                } else {
                    dbgWindowPrint(w->window, x + pos, y, knob, 0xF);
                }
            }
        }
    } else if (w->type == 1) {
        if (*(char **)w->target != 0) {
            w->text = *(char **)w->target;
        }
    }
    if (w->type == 3) {
        u32 j;
        s32 color;

        x = w->x;
        y = w->y + (w->h >> 1);
        i = strlen(w->text) - w->min;
        while ((u32)(w->value - w->min) >= w->w && w->max >= w->value && w->min != w->value) {
            w->min++;
        }
        if (i >= w->w) {
            i = w->w - 1;
        }
        for (j = 0; j < w->w; j++) {
            box[j] = ' ';
        }
        box[j] = 0;
        dbgWindowPrint(w->window, x, y, box, 0xA);
        if (w->enabled && (w->flags & 0x20)) {
            dbgWindowPrint(w->window, x + w->value - w->min, y, dbgTextCursorMark, 0xC);
        }
        width = (u8)w->text[w->min + i];
        w->text[w->min + i] = 0;
        dbgWindowPrint(w->window, x, y, w->text + w->min, (w->enabled && (w->flags & 0x20)) ? 7 : 5);
        w->text[w->min + i] = width;
        w->flags &= ~0x20;
    } else if (w->type == 6) {
        char **items;

        for (i = 0; i < width; i++) {
            line[i] = ' ';
        }
        line[i] = 0;
        items = (char **)w->text;
        for (i = 0; (s32)i < (w->max < w->min ? w->max : w->min); i++) {
            if ((s32)(i + w->value) >= w->max) {
                break;
            }
            if (i + w->value == w->line) {
                dbgWindowPrint(w->window, x, y + i, line, 0xC);
            }
            dbgWindowPrint(w->window, x, y + i, items[i + w->value], 7);
        }
    } else if (w->text != 0) {
        if (w->enabled) {
            i = (w->flags & 2) ? 5 : 7;
        } else {
            i = 1;
        }
        if (w->type == 2) {
            if (w->flags & 4) {
                width = w->w;
                width--;
                width -= strlen(w->text);
                width >>= 1;
                dbgWindowPrint(w->window, w->x + width, w->y, D_0040194C, 1);
            }
            width = w->w;
            width--;
            width -= strlen(w->text);
            width >>= 1;
            width++;
            dbgWindowPrint(w->window, w->x + width, w->y, w->text, i);
        } else if (w->flags & 0x20) {
            dbgWindowPrint(w->window, w->x, w->y, w->text, i);
        } else {
            dbgWindowPrint(w->window, w->x + ((w->w - strlen(w->text)) >> 1), w->y, w->text, i);
        }
    }
}

void dbgWidgetsRedraw(DbgWindow *window) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window) {
            dbgWidgetDraw(&dbgWidgets[i]);
        }
    }
}

void dbgWidgetsDraw(DbgWindow *window) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgWidgets[i].window == window) {
            dbgWidgetDraw(&dbgWidgets[i]);
        }
    }
}

static __inline__ s32 Round(f32 t) {
    return (t >= 0.0f) ? (t + 0.5f) : (t - 0.5f);
}

void dbgSliderDrag(DbgWidget *s) {
    s32 old;
    s32 at;
    s32 span;
    u32 range;
    f32 pos;

    if (!(dbgPointer.held & 1)) {
        s->flags = (s->flags & (~0x80)) ^ 2;
        return;
    }
    old = s->value;
    if (s->flags & 0x10) {
        at = ((dbgPointer.y / dbgCellHeight) - s->window->y) - s->y;
        span = s->max - s->min;
        range = s->h - 1;
        pos = (f32)at / (f32)range;
        pos *= span;
        s->value = Round(pos) + s->min;
    } else {
        at = ((dbgPointer.x / dbgCellWidth) - s->window->x) - s->x;
        span = s->max - s->min;
        range = s->w - 1;
        pos = (f32)at / (f32)range;
        pos *= span;
        s->value = Round(pos) + s->min;
    }
    if (s->value < s->min) {
        s->value = s->min;
    } else
        if (s->max < s->value) {
        s->value = s->max;
    }
    if ((s->action != 0) && (old != s->value)) {
        s->action(s);
    }
}

void dbgSliderPress(DbgWidget *w) {
    s32 x = (dbgPointer.x / dbgCellWidth) - w->window->x;
    s32 y = (dbgPointer.y / dbgCellHeight) - w->window->y;
    s32 range = w->max - w->min;
    f32 at = (f32) (w->value - w->min) / (f32) range;
    long hit;
    if (w->flags & 0x10) {
        f32 step = at * ((f32) (w->h - 1));
        s32 offset;
        if (step >= 0.0f) {
            offset = (s32) ((at * ((f32) (w->h - 1))) + 0.5f);
        } else {
            offset = (s32) ((at * ((f32) (w->h - 1))) - 0.5f);
        }
        hit = dbgPointInRect(w->x, w->y + offset, 1, 1, x, y);
    } else {
        f32 step = at * ((f32) (w->w - 1));
        s32 offset;
        if (step >= 0.0f) {
            offset = (s32) ((at * ((f32) (w->w - 1))) + 0.5f);
        } else {
            offset = (s32) ((at * ((f32) (w->w - 1))) - 0.5f);
        }
        hit = dbgPointInRect(w->x + offset, w->y, 1, 1, x, y);
    }
    if (hit != 0) {
        w->flags = (w->flags ^ 2) | 0x80;
    }
}

/* Keep the widgets that are being held down up to date. */
void dbgWidgetsUpdate(void) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].window != 0 && (dbgWidgets[i].flags & 0x80)) {
            if (dbgWidgets[i].type == 5) {
                if (dbgPointer.held & 1) {
                    dbgSliderDrag(&dbgWidgets[i]);
                } else {
                    dbgWidgets[i].flags = (dbgWidgets[i].flags & ~0x80) ^ 2;
                }
            } else if (dbgWidgets[i].type == 6) {
                if (!(dbgPointer.held & 1)) {
                    dbgWidgets[i].flags &= ~0x80;
                    break;
                }
                if (dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h,
                                  dbgPointer.x / dbgCellWidth - dbgWidgets[i].window->x,
                                  dbgPointer.y / dbgCellHeight - dbgWidgets[i].window->y) != 0) {
                    s32 at = dbgWidgets[i].value + dbgPointer.y / dbgCellHeight - dbgWidgets[i].window->y - dbgWidgets[i].y;

                    if (dbgWidgets[i].line != at) {
                        dbgWidgets[i].line = at;
                        dbgHoldCount = 0;
                    }
                }
            } else {
                if (dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h,
                                  dbgPointer.x / dbgCellWidth - dbgWidgets[i].window->x,
                                  dbgPointer.y / dbgCellHeight - dbgWidgets[i].window->y) == 0) {
                    dbgWidgets[i].flags = (dbgWidgets[i].flags & ~0x80) ^ 2;
                }
            }
        }
    }
    dbgHoldCount++;
}

void dbgWidgetRelease(DbgWidget *w) {
    if (dbgPointer.held & 1) {
        return;
    }
    w->flags &= ~0x80;
    if (dbgPointInRect(w->x, w->y, w->w, w->h, dbgPointer.x / dbgCellWidth - w->window->x, dbgPointer.y / dbgCellHeight - w->window->y)) {
        if (w->type == 2) {
            w->flags ^= 4;
        }
        if (w->action != 0) {
            w->action(w);
        }
    }
    if (w->line == 0) {
        w->flags ^= 2;
    }
}

void dbgWidgetPress(DbgWidget *w) {
    s32 line;
    if (w->enabled == 0) {
        return;
    }
    if (w->type == 1) {
        DbgMenu *menu = w->target;
        menu->dx = ((w->w < menu->width) ? ((w->w >> 1) - (menu->width >> 1)) : ((menu->width >> 1) - (w->w >> 1))) + w->x;
        menu->dy = w->y;
        menu->buttons = 1;
        dbgMenuOpen(menu);
        return;
    } else
        if (w->type == 5) {
        dbgSliderPress(w);
        return;
    } else
        if (w->type == 6) {
        w->flags |= 0x80;
        line = ((w->value + (dbgPointerY[0] / dbgCellHeight)) - w->window->y) - w->y;
        if (w->line != line) {
            w->line = line;
            dbgHoldCount = 0;
            return;
        }
        if (dbgHoldCount < 0x11) {
            dbgHoldCount = 0x11;
            if (w->action != 0) {
                w->action(w);
            }
            return;
        }
        dbgHoldCount = 0;
    } else {
        w->flags = (w->flags | 0x80) ^ 2;
    }
}

s32 dbgWidgetsKey(u8 key, DbgWindow *window) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].window != 0 && dbgWidgets[i].window == window && dbgWidgets[i].type == 3 && dbgWidgets[i].enabled != 0) {
            if (dbgWidgets[i].line != 0 || dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h, dbgPointer.x / dbgCellWidth - window->x, dbgPointer.y / dbgCellHeight - window->y) != 0) {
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

s32 dbgWidgetsPointer(s32 px, s32 py, DbgWindow *window) {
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

void dbgWidgetEnable(DbgWidget *w) {
    w->enabled = 1;
}

void dbgWidgetDisable(DbgWidget *w) {
    w->enabled = 0;
}

/* An image label's picture. It shares the scroll slot (offset 28) with a
 * list's slider: a widget without text and with something there is measured
 * by the picture's size. */
typedef struct DbgImage {
    s32 unk0;
    s32 width;
    s32 height;
} DbgImage;

/* Compute a widget's natural width and height: the text's length (a text box
 * a fixed 0x18), the picture's size, or a slider's minimums. */
void dbgWidgetMeasure(u32 *w, u32 *h, DbgWidget *item) {
    u32 rows = 0;
    u32 columns = 0;
    if (item->text != 0) {
        rows = 1;
        if (item->type == 3) {
            columns = 0x18;
        } else {
            columns = strlen(item->text);
        }
    } else
        if (item->scroll != 0) {
        columns = ((DbgImage *)item->scroll)->width + 8;
        rows = ((DbgImage *)item->scroll)->height + 8;
    }
    if (item->type == 2) {
        columns++;
        if (item->text == 0) {
            rows = 1;
            columns = 1;
        }
    } else
        if (item->type == 5) {
        if (item->flags & 0x10) {
            rows = 1;
            *h = ((*h) != 0) ? (*h) : (rows);
            columns = (*h) * 6;
            *w = (columns < (*w)) ? (*w) : (columns);
        } else {
            /* Both arms the same: the branch makes the allocation put
             * columns in a2, as the disc has it. */
            if (item->text) {
                columns = 1;
            } else {
                columns = 1;
            }
            {
                u32 t = *w;
                if ((item->flags & 0x10) >= t) {
                    t = columns;
                }
                *w = t;
            }
            rows = (*w) * 6;
            *h = (rows < (*h)) ? (*h) : (rows);
        }
    }
    *w = (columns < (*w)) ? (*w) : (columns);
    *h = (rows < (*h)) ? (*h) : (rows);
}
/* Take a free widget slot, searching from the end of the array, and fill it
 * in.  The window pointer marks a slot as in use. */
DbgWidget *dbgWidgetCreate(s32 window, s32 x, s32 y, s32 w, s32 h, s32 text, s32 scroll, s32 action) {
    s32 i;

    for (i = 0x7F; i >= 0 && dbgWidgets[i].window != 0; i--) {
    }

    dbgWidgets[i].x = x;
    dbgWidgets[i].y = y;
    dbgWidgets[i].w = w;
    dbgWidgets[i].h = h;
    dbgWidgets[i].flags = 0;
    dbgWidgets[i].line = 0;
    dbgWidgets[i].enabled = 1;
    dbgWidgets[i].window = window;
    dbgWidgets[i].text = text;
    dbgWidgets[i].scroll = scroll;
    dbgWidgets[i].action = action;
    dbgWidgets[i].type = 0;
    dbgWidgetMeasure(&dbgWidgets[i].w, &dbgWidgets[i].h, &dbgWidgets[i]);
    return &dbgWidgets[i];
}
