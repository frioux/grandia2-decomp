#include "common.h"

typedef struct {
    s32 unk0;
    s32 used;
    u8 pad[0x38];
} E;
extern E dbgWidgets[];

void dbgWidgetsInit(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        dbgWidgets[i].used = 0;
    }
}

#pragma cc 991111-01

typedef struct Widget {
    s32 type;
    struct Window *window;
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
    char **target;
    s32 min;
    s32 max;
    s32 value;
} Widget;
extern u32 strlen(const char *);
extern void dbgWindowPrint(struct Window *, s32, s32, char *, s32);
extern char *D_0040194C;
extern char D_00401950[];
extern char dbgTextCursorMark[];

/* G: 8 */
#define ROUND(v) ((v) >= 0.0f ? (v) + 0.5f : (v) - 0.5f)

/* Draw a widget by its type: 5 slider, 1 label with changing text, 3 text box,
 * 6 list, 2 toggle, others text. */
void dbgWidgetDraw(Widget *w) {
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
        if (*w->target != 0) {
            w->text = *w->target;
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
