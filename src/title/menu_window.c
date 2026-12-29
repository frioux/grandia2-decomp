/* The menu's windows: the frame with its borders, the divider lines, and windows that slide in. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 a, r, g, b;
} Argb;

typedef union {
    u32 color;
    struct {
        u8 b, g, r, a;
    } argb;
} NJS_COLOR;

/* an entry of the table at gMenuWindowSlots */
typedef struct {
    s32 used;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    f32 unk18;
} TableEntry;

extern s32 gMenuWindowSlots;
extern struct NJS_TEXLIST titleCardTexList;
extern NJS_TEXANIM gMenuWindowTexAnims;
extern void DrawTriangle2DScaled(NJS_POINT2COL *, s32, s32, f32);
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

#define njSetConstantMaterialFn (*(void (**)(Argb *))njSetConstantMaterialSlot)

/* takes a free entry of the four at gMenuWindowSlots and fills it; returns its number */
s32 MenuTableAdd(s32 used, s32 value4, s32 value8, f32 value18) {
    TableEntry *entry;
    s32 i;
    s32 found;

    i = 0;
    entry = (TableEntry *)&gMenuWindowSlots;
    if (gMenuWindowSlots != 0) {
    next:
        i += 1;
        found = i < 4;
        entry++;
        if (found != 0) {
            if (entry->used == 0) {
                do { } while (0); /* matching quirk */
                goto take;
            }
            goto next;
        }
        return 0;
    }
    found = 1;
take:
    if (found == 0) {
        return 0;
    }
    entry->used = used;
    entry->unk4 = value4;
    entry->unk8 = value8;
    entry->unk10 = 1024.0f;
    entry->unk14 = 0;
    entry->unkC = 1024.0f;
    entry->unk18 = value18;
    return i;
}

/* the window's background and nine-piece frame; style 1 is the green one */
void MenuDrawWindow(MenuWindow *win, s32 kind) {
    NJS_POINT2COL quad;
    NJS_POINT2 points[4];
    NJS_COLOR col[4];
    NJS_POINT2 uv[2];
    NJS_SPRITE sprite;
    Argb argb;
    Argb white;
    f32 w;
    f32 h;

    quad.p = points;
    quad.col = col;
    quad.tex = uv;
    quad.num = 4;
    if (kind == 0) {
        ((NJS_COLOR *)quad.col)[0].color = 0x80000040;
        ((NJS_COLOR *)quad.col)[1].color = 0x80000040;
        ((NJS_COLOR *)quad.col)[2].color = 0x80004040;
        ((NJS_COLOR *)quad.col)[3].color = 0x80004040;
    } else {
        ((NJS_COLOR *)quad.col)[0].color = 0x80002000;
        ((NJS_COLOR *)quad.col)[1].color = 0x80002000;
        ((NJS_COLOR *)quad.col)[2].color = 0x8040A020;
        ((NJS_COLOR *)quad.col)[3].color = 0x8040A020;
    }
    ((NJS_COLOR *)quad.col)[0].argb.a = ((NJS_COLOR *)quad.col)[0].argb.a * win->alpha;
    ((NJS_COLOR *)quad.col)[1].argb.a = ((NJS_COLOR *)quad.col)[1].argb.a * win->alpha;
    ((NJS_COLOR *)quad.col)[2].argb.a = ((NJS_COLOR *)quad.col)[2].argb.a * win->alpha;
    ((NJS_COLOR *)quad.col)[3].argb.a = ((NJS_COLOR *)quad.col)[3].argb.a * win->alpha;
    quad.p[0].x = quad.p[2].x = win->x;
    quad.p[0].y = quad.p[1].y = win->y;
    quad.p[1].x = quad.p[3].x = win->x + win->width;
    quad.p[2].y = quad.p[3].y = win->y + win->height;
    DrawTriangle2DScaled(&quad, 2, 0x62, win->pri + 0.01f - 2.0f);
    argb.a = win->alpha;
    argb.r = argb.g = argb.b = 1.0f;
    njSetConstantMaterialFn(&argb);
    w = win->width + 16.0f;
    h = win->height + 16.0f;
    sprite.ang = 0;
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gMenuWindowTexAnims;
    sprite.p.x = win->x - 16.0f;
    sprite.p.y = win->y - 16.0f;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    DrawSprite2D(&sprite, 0, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 8, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 9, win->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.x += w;
    DrawSprite2D(&sprite, 1, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 0xA, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 0xB, win->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.y += h;
    DrawSprite2D(&sprite, 3, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 0xE, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 0xF, win->pri + 0.01f, 0x22);
    sprite.p.y += 16.0f;
    sprite.p.x -= w;
    DrawSprite2D(&sprite, 2, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 0xC, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 0xD, win->pri + 0.01f, 0x22);
    sprite.sy = 1.0f;
    sprite.p.x = win->x + 16.0f;
    sprite.p.y = win->y - 16.0f;
    sprite.sx = (s32)(win->width * 0.0625f) - 1;
    DrawSprite2D(&sprite, 4, win->pri + 0.01f, 0x22);
    sprite.p.y += h;
    DrawSprite2D(&sprite, 5, win->pri + 0.01f, 0x22);
    if (win->width % 16) {
        sprite.sy = 1.0f;
        sprite.p.y = win->y - 16.0f;
        sprite.sx = (win->width % 16) * 0.0625f;
        DrawSprite2D(&sprite, 4, win->pri + 0.01f, 0x22);
        sprite.p.y += h;
        DrawSprite2D(&sprite, 5, win->pri + 0.01f, 0x22);
        sprite.p.x += 16.0f;
    }
    sprite.sx = 1.0f;
    sprite.p.y = win->y + 16.0f;
    sprite.p.x = win->x - 16.0f;
    sprite.sy = (s32)(win->height * 0.0625f) - 1;
    DrawSprite2D(&sprite, 6, win->pri + 0.01f, 0x22);
    sprite.p.x += w;
    DrawSprite2D(&sprite, 7, win->pri + 0.01f, 0x22);
    if (win->height % 16) {
        sprite.sx = 1.0f;
        sprite.p.x = win->x - 16.0f;
        sprite.sy = (win->height % 16) * 0.0625f;
        DrawSprite2D(&sprite, 6, win->pri + 0.01f, 0x22);
        sprite.p.x += w;
        DrawSprite2D(&sprite, 7, win->pri + 0.01f, 0x22);
        sprite.p.y += 16.0f;
    }
    white.a = 1.0f;
    white.r = white.g = white.b = 1.0f;
    njSetConstantMaterialFn(&white);
}

/* one frame of a sliding window: move it, fade it by its style, draw it */
void MenuMovingWindowDraw(MovingWindow *moving, s32 style) {
    MenuWindow window;
    f32 x;
    f32 y;

    if (moving->window.state == 0) {
        return;
    }
    if (moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
    window.state = moving->window.state;
    window.width = moving->window.width;
    window.height = moving->window.height;
    x = moving->window.x;
    y = moving->window.y;
    window.x = x;
    window.y = y;
    if (moving->window.state == 1) {
        if (moving->frames != 0) {
            window.alpha = moving->window.alpha = (8 - moving->frames) * 0.075 + 0.4;
        } else {
            window.alpha = moving->window.alpha = 1.0f;
        }
    } else if (moving->window.state == 2) {
        if (moving->frames != 0) {
            window.alpha = moving->window.alpha = moving->frames * 0.075 + 0.4;
        } else {
            window.alpha = moving->window.alpha = 0.0f;
        }
    } else if (moving->window.state == 3) {
        window.alpha = moving->window.alpha;
    }
    window.pri = moving->window.pri;
    if (window.alpha != 0.0f && !(x >= 640.0f) && !(y >= 480.0f)) {
        MenuDrawWindow(&window, style);
        window.alpha = 1.0f;
    }
}

/* the lines that divide a window */
void MenuDrawWindowDivider(MenuWindow *w, s32 style) {
    NJS_SPRITE sprite;
    Argb tint;
    Argb white;
    f32 width;
    f32 right;
    s32 columns;
    s32 rows;
    s32 i;

    tint.a = w->alpha;
    tint.b = 1.0f;
    tint.g = 1.0f;
    tint.r = 1.0f;
    (*(void (**)(Argb *))njSetConstantMaterialSlot)(&tint);
    width = w->width;
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gMenuWindowTexAnims;
    sprite.ang = 0;
    sprite.p.z = 0;
    right = width + 16.0f;
    if (w->width != 0) {
        columns = width * 0.0625f;
        sprite.p.y = w->y - 16.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.x = w->x - 16.0f;
        DrawSprite2D(&sprite, 0x11, w->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = w->x + right - 16.0f;
        DrawSprite2D(&sprite, 0x10, w->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = w->x;
        for (i = 0; i < columns; i++) {
            DrawSprite2D(&sprite, 0x14, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
        if (w->width % 16) {
            sprite.sy = 1.0f;
            sprite.sx = (w->width % 16) * 0.0625f;
            DrawSprite2D(&sprite, 0x14, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
    }
    if (w->height != 0) {
        sprite.sx = 1.0f;
        sprite.p.y = w->y;
        sprite.p.x = w->x - 16.0f;
        rows = (s32)(w->height * 0.0625f) - 2;
        sprite.sy = 1.0f;
        for (i = 0; i < rows; i++) {
            DrawSprite2D(&sprite, 0x15, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
        if (w->height % 16) {
            sprite.sx = 1.0f;
            sprite.sy = (w->height % 16) * 0.0625f;
            DrawSprite2D(&sprite, 0x15, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
    }
    white.a = 1.0f;
    white.b = 1.0f;
    white.g = 1.0f;
    white.r = 1.0f;
    (*(void (**)(Argb *))njSetConstantMaterialSlot)(&white);
}

/* moves a window a step nearer to its place and draws it */
void MenuMovingWindowDrawDivider(MovingWindow *m, s32 kind) {
    MenuWindow w;

    if (m->frames != 0) {
        m->frames--;
        m->window.x += m->dx;
        m->window.y += m->dy;
    }
    w.state = m->window.state;
    w.width = m->window.width;
    w.height = m->window.height;
    w.x = m->window.x;
    w.y = m->window.y;
    w.alpha = m->window.alpha;
    w.pri = m->window.pri;
    MenuDrawWindowDivider(&w, kind);
}
