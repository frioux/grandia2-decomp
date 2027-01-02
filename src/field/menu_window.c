/* The menu's windows: adding, drawing and sliding them. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

#define njSetConstantMaterialFn (*(void (**)(Argb *))njSetConstantMaterialSlot)

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb;

typedef union {
    u32 argb;
    struct {
        u8 b;
        u8 g;
        u8 r;
        u8 a;
    } c;
} Color;

/* four windows beside the pages' own */
extern MenuWindow gMenuWindowSlots[];
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXANIM gMenuWindowFrameAnim[];
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);
extern u8 gFieldShopOpen;
extern MovingWindow *gMovingWindows;

/* takes a free window and returns its number; 0 also when none is free */
s32 MenuWindowAdd(s32 state, s32 width, s32 height, f32 pri) {
    MenuWindow *window = gMenuWindowSlots;
    s32 i = 0;
    s32 found;

    if (window->state != 0) {
        for (;;) {
            i++;
            found = i < 4;
            window++;
            if (!found) {
                return 0;
            }
            if (window->state == 0) {
                break;
            }
        }
    } else {
        found = 1;
    }
    if (!found) {
        return 0;
    }
    window->state = state;
    window->width = width;
    window->height = height;
    window->y = 1024.0f;
    window->x = 1024.0f;
    window->alpha = 0.0f;
    window->pri = pri;
    return i;
}

/* draws a window: the shaded square and the frame round it, in one of two colours */
void MenuDrawWindow(MenuWindow *window, s32 style) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Color colors[4];
    u8 uv[0x10];
    NJS_SPRITE sprite;
    Argb argb;
    Argb white;
    f32 right;
    f32 bottom;

    poly.p = points;
    poly.col = colors;
    poly.tex = uv;
    poly.num = 4;
    if (style == 0) {
        ((Color *)poly.col)[0].argb = 0x80000040;
        ((Color *)poly.col)[1].argb = 0x80000040;
        ((Color *)poly.col)[2].argb = 0x80004040;
        ((Color *)poly.col)[3].argb = 0x80004040;
    } else {
        ((Color *)poly.col)[0].argb = 0x80002000;
        ((Color *)poly.col)[1].argb = 0x80002000;
        ((Color *)poly.col)[2].argb = 0x8040A020;
        ((Color *)poly.col)[3].argb = 0x8040A020;
    }
    ((Color *)poly.col)[0].c.a *= window->alpha;
    ((Color *)poly.col)[1].c.a *= window->alpha;
    ((Color *)poly.col)[2].c.a *= window->alpha;
    ((Color *)poly.col)[3].c.a *= window->alpha;
    poly.p[0].x = poly.p[2].x = window->x;
    poly.p[0].y = poly.p[1].y = window->y;
    poly.p[1].x = poly.p[3].x = window->x + window->width;
    poly.p[2].y = poly.p[3].y = window->y + window->height;
    DrawTriangle2DScaled(&poly, 2, window->pri + 0.01f - 2.0f, 0x62);
    argb.a = window->alpha;
    argb.b = 1.0f;
    argb.g = 1.0f;
    argb.r = 1.0f;
    njSetConstantMaterialFn(&argb);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = gMenuWindowFrameAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    right = window->width + 16.0f;
    bottom = window->height + 16.0f;
    sprite.p.x = window->x - 16.0f;
    sprite.p.y = window->y - 16.0f;
    DrawSprite2D(&sprite, 0, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 8, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 9, window->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.x += right;
    DrawSprite2D(&sprite, 1, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 10, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 11, window->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.y += bottom;
    DrawSprite2D(&sprite, 3, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 14, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 15, window->pri + 0.01f, 0x22);
    sprite.p.y += 16.0f;
    sprite.p.x -= right;
    DrawSprite2D(&sprite, 2, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 12, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 13, window->pri + 0.01f, 0x22);

    sprite.p.x = window->x + 16.0f;
    sprite.sx = (s32)(window->width * 0.0625f) - 1;
    sprite.sy = 1.0f;
    sprite.p.y = window->y - 16.0f;
    DrawSprite2D(&sprite, 4, window->pri + 0.01f, 0x22);
    sprite.p.y += bottom;
    DrawSprite2D(&sprite, 5, window->pri + 0.01f, 0x22);
    if (window->width % 16) {
        sprite.p.y = window->y - 16.0f;
        sprite.sy = 1.0f;
        sprite.sx = window->width % 16 * 0.0625f;
        DrawSprite2D(&sprite, 4, window->pri + 0.01f, 0x22);
        sprite.p.y += bottom;
        DrawSprite2D(&sprite, 5, window->pri + 0.01f, 0x22);
        sprite.p.x += 16.0f;
    }

    sprite.p.y = window->y + 16.0f;
    sprite.sy = (s32)(window->height * 0.0625f) - 1;
    sprite.sx = 1.0f;
    sprite.p.x = window->x - 16.0f;
    DrawSprite2D(&sprite, 6, window->pri + 0.01f, 0x22);
    sprite.p.x += right;
    DrawSprite2D(&sprite, 7, window->pri + 0.01f, 0x22);
    if (window->height % 16) {
        sprite.p.x = window->x - 16.0f;
        sprite.sx = 1.0f;
        sprite.sy = window->height % 16 * 0.0625f;
        DrawSprite2D(&sprite, 6, window->pri + 0.01f, 0x22);
        sprite.p.x += right;
        DrawSprite2D(&sprite, 7, window->pri + 0.01f, 0x22);
        sprite.p.y += 16.0f;
    }

    white.a = 1.0f;
    white.b = 1.0f;
    white.g = 1.0f;
    white.r = 1.0f;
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

/* draws a window's title bar, and the edge down its left side */
void MenuDrawWindowDivider(MenuWindow *window, s32 style) {
    NJS_SPRITE sprite;
    Argb argb;
    Argb white;
    f32 right;
    s32 i;
    s32 count;
    s32 rows;

    argb.a = window->alpha;
    argb.b = 1.0f;
    argb.g = 1.0f;
    argb.r = 1.0f;
    njSetConstantMaterialFn(&argb);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = gMenuWindowFrameAnim;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    right = window->width + 16.0f;
    if (window->width != 0) {
        sprite.sx = 1.0f;
        sprite.p.y = window->y - 16.0f;
        sprite.sy = 1.0f;
        count = window->width * 0.0625f;
        sprite.p.x = window->x - 16.0f;
        DrawSprite2D(&sprite, 17, window->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = window->x + right - 16.0f;
        DrawSprite2D(&sprite, 16, window->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = window->x;
        for (i = 0; i < count; i++) {
            DrawSprite2D(&sprite, 20, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
        if (window->width % 16) {
            sprite.sy = 1.0f;
            sprite.sx = window->width % 16 * 0.0625f;
            DrawSprite2D(&sprite, 20, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
    }
    if (window->height != 0) {
        sprite.p.x = window->x - 16.0f;
        sprite.p.y = window->y;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        rows = window->height * 0.0625f;
        for (i = 0; i < rows - 2; i++) {
            DrawSprite2D(&sprite, 21, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
        if (window->height % 16) {
            sprite.sx = 1.0f;
            sprite.sy = window->height % 16 * 0.0625f;
            DrawSprite2D(&sprite, 21, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
    }
    white.a = 1.0f;
    white.b = 1.0f;
    white.g = 1.0f;
    white.r = 1.0f;
    njSetConstantMaterialFn(&white);
}

/* a sliding window's title bar and edge; only the shop moves it here */
void MenuMovingWindowDrawDivider(MovingWindow *moving, s32 style) {
    MenuWindow window;

    if (gFieldShopOpen != 0 && moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
    window.state = moving->window.state;
    window.width = moving->window.width;
    window.height = moving->window.height;
    window.x = moving->window.x;
    window.y = moving->window.y;
    window.alpha = moving->window.alpha;
    window.pri = moving->window.pri;
    MenuDrawWindowDivider(&window, style);
}

/* closes all eight sliding windows */
void MenuMovingWindowsClear(void) {
    MovingWindow *window = gMovingWindows;
    s32 i;

    for (i = 0; i < 8; i++, window++) {
        window->window.state = 0;
    }
}

extern u16 gMenuPage;
extern const MenuWindow gMenuWindowPlaces[]; /* where each page's windows go */

/* closes the moving windows, then opens those of the current page in their places */
void MenuWindowsSetup(void) {
    MovingWindow *panel = gMovingWindows;
    s32 first = 0;
    s32 count = 0;
    s32 i;
    for (i = 0; i < 8; i++, panel++) {
        panel->window.state = 0;
    }
    if (gMenuPage == 0xFFFF) {
        return;
    }
    panel = gMovingWindows;
    switch (gMenuPage & 0xF000) {
        case 0x6000:
            first += 3;
        case 0x5000:
            first += 3;
        case 0x4000:
            first += 2;
        case 0x3000:
            first += 5;
        case 0x2000:
            first += 3;
        case 0x1000:
            first += 1;
        case 0:
            break;
    }
    switch (gMenuPage & 0xF000) {
        case 0:
            count = 1;
            break;
        case 0x1000:
            count = 3;
            break;
        case 0x2000:
            count = 5;
            break;
        case 0x3000:
            count = 2;
            break;
        case 0x4000:
            count = 3;
            break;
        case 0x5000:
            count = 3;
            break;
        case 0x6000:
            count = 2;
            break;
    }
    for (i = 0; i < count; i++, panel++) {
        panel->window.state = 2;
        panel->window.alpha = 0.0f;
        panel->window.pri = -32.0f;
        panel->window.width = gMenuWindowPlaces[first + i].width;
        panel->window.height = gMenuWindowPlaces[first + i].height;
        panel->window.x = gMenuWindowPlaces[first + i].x;
        panel->window.y = gMenuWindowPlaces[first + i].y;
        panel->dx = 0.0f;
        panel->dy = 0.0f;
        panel->frames = 0;
    }
}
