/*
 * The card screen's scrolling background, the single cells and arrows drawn
 * over it, the bar behind a chosen line and the colour boxes.
 */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef union {
    s32 all;
    u8 c[4];
} Argb8;

/* the njDrawScroll description of the background */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    NJS_TEXLIST *tlist;
    s32 *uv;
    f32 x;
    f32 y;
    s32 unk1C;
    s32 unk20;
    f32 unk24;
    s16 unk28;
    f32 unk2C;
    f32 unk30;
    u8 unk34[8];
    s16 unk3C;
    f32 unk40;
    f32 unk44;
    u8 unk48[0x10];
    s32 unk58;
    u8 unk5C[0x14];
    u8 color[4];
} Panel;

typedef struct {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    Argb8 colors[4];
} Gradient;

extern void *TitleHeapAlloc(s32 size);
extern void TitleHeapFree();
extern s32 *gMenuBackgroundUv;
extern Panel *gMenuBackground;
extern s32 gMenuFrame;
extern struct NJS_TEXLIST titleCardTexList;
extern struct NJS_TEXLIST titleCardTextTexList;
extern NJS_TEXANIM gMenuBackgroundCells[]; /* 8 rows of 16 tiles */
extern NJS_TEXANIM gMenuScreenIconAnim;   /* the screen's icon */
extern NJS_TEXANIM gMenuPortIconAnim;
extern NJS_TEXANIM gMenuArrowAnim;
extern u32 ColorFromHue(f32 hue);
extern void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
extern void DrawPolygon2DScaled(NJS_POINT2COL *poly, s32 n, s32 attr, f32 pri);
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

/* allocates the background and cuts its texture into 16x16 tiles */
void MenuBackgroundAlloc(void) {
    s32 i;
    s32 j;
    void *block;
    s32 w;
    s32 h;
    w = 16;
    h = 16;
    gMenuBackgroundUv = block = TitleHeapAlloc(0x20);
    gMenuBackground = block = TitleHeapAlloc(0x74);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            gMenuBackgroundCells[i * 16 + j].sx = w;
            gMenuBackgroundCells[i * 16 + j].sy = h;
            gMenuBackgroundCells[i * 16 + j].cx = 0;
            gMenuBackgroundCells[i * 16 + j].cy = 0;
            gMenuBackgroundCells[i * 16 + j].u1 = (j * w) + 1;
            gMenuBackgroundCells[i * 16 + j].v1 = (h * i) + 1;
            gMenuBackgroundCells[i * 16 + j].u2 = (j * w) + 16;
            gMenuBackgroundCells[i * 16 + j].v2 = (i * h) + 16;
            gMenuBackgroundCells[i * 16 + j].texid = 4;
            gMenuBackgroundCells[i * 16 + j].attr = 0;
        }
    }
}

void MenuBackgroundFree(void) {
    TitleHeapFree(gMenuBackgroundUv);
    TitleHeapFree(gMenuBackground);
}

void MenuBackgroundInit(void) {
    s32 *uv = gMenuBackgroundUv;
    f32 depth;
    Panel *panel = gMenuBackground;

    *uv++ = 0;
    *uv++ = 0x8000;
    panel->unk2C = 1.0f;
    *uv++ = 0x80;
    *uv++ = 0x8080;
    *uv++ = 0x80;
    *uv++ = 0x8080;
    *uv++ = 0;
    *uv++ = 0x8000;
    panel->unk0 = 0x40;
    panel->unk2 = 4;
    panel->unk4 = 2;
    panel->unk30 = 1.0f;
    panel->unk6 = 0;
    panel->unk8 = 0;
    panel->tlist = &titleCardTexList;
    panel->uv = gMenuBackgroundUv;
    panel->x = 0;
    panel->y = 0;
    panel->unk1C = 0;
    depth = 256.0f;
    panel->unk20 = 0;
    panel->unk24 = -depth;
    panel->unk28 = 0;
    panel->unk3C = 0;
    panel->unk40 = 320.0f;
    panel->unk44 = 240.0f;
    panel->unk58 = 0x8000A;
    panel->color[0] = panel->color[1] = panel->color[2] = panel->color[3] = 0xFF;
}

void MenuBackgroundDraw(void) {
    gMenuBackground->x -= 1.0f;
    gMenuBackground->y -= 1.0f;
    (*(void (**)(Panel *))njDrawScrollSlot)(gMenuBackground);
}

void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleCardTextTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    sprite.p.y = y;
    sprite.tanim = tanim;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    sprite.p.y = y;
    sprite.tanim = tanim;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawScreenIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.tanim = &gMenuScreenIconAnim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 16.0f;
    sprite.p.z = 0;
    sprite.p.y = y + 16.0f;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawArrowScaled(s32 n, f32 x, f32 y, f32 scale) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.tanim = &gMenuArrowAnim;
    sprite.sx = scale;
    sprite.sy = scale;
    sprite.p.z = 0;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

/* draws icon n of the port row, the higher numbers a little behind */
void MenuDrawPortIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.ang = 0;
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gMenuPortIconAnim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x;
    sprite.p.y = y;
    sprite.p.z = 0;
    if (n < 3 || n == 7) {
        DrawSprite2D(&sprite, n, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, n, -15.0f, 0x22);
    }
}

static inline void InitPoly(NJS_POINT2COL *poly, NJS_POINT2 *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->num = 4;
    poly->tex = tex;
}

/* the green bar behind a chosen line */
void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    InitPoly(&poly, points, colors, uv);
    ((Argb8 *)poly.col)[0].all = 0x8010D010;
    ((Argb8 *)poly.col)[1].all = 0x8010D010;
    ((Argb8 *)poly.col)[2].all = 0x801080A0;
    ((Argb8 *)poly.col)[3].all = 0x801080A0;
    right = x + width;
    bottom = y + height;
    x -= 0.0f;
    y += 0.0f;
    poly.p[0].x = poly.p[3].x = x;
    poly.p[1].x = poly.p[2].x = right;
    poly.p[0].y = poly.p[1].y = y;
    poly.p[2].y = poly.p[3].y = bottom;
    njDrawPolygon2D(&poly, 4, -16.1f, 0x60);
}

void MenuDrawRainbowCursor(s32 w, s32 h, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 p[4];
    Argb8 col[4];
    u32 tex[4];
    f32 d;

    poly.p = p;
    poly.col = col;
    poly.tex = tex;
    poly.num = 4;
    ((Argb8 *)poly.col)[0].all = ColorFromHue((gMenuFrame % 128) * (1.0f / 128) * 65536.0f);
    ((Argb8 *)poly.col)[1].all = ColorFromHue(((gMenuFrame + 0x20) % 128) * (1.0f / 128) * 65536.0f);
    ((Argb8 *)poly.col)[2].all = ColorFromHue(((gMenuFrame + 0x40) % 128) * (1.0f / 128) * 65536.0f);
    ((Argb8 *)poly.col)[3].all = ColorFromHue(((gMenuFrame + 0x60) % 128) * (1.0f / 128) * 65536.0f);
    {
        Argb8 *c = (Argb8 *)poly.col;

        c[3].c[3] = 0xFF;
        c[2].c[3] = 0xFF;
        c[1].c[3] = 0xFF;
        c[0].c[3] = 0xFF;
    }
    d = __builtin_fabsf((gMenuFrame % 16) - 16.0f);
    poly.p[0].x = poly.p[3].x = x - d;
    poly.p[1].x = poly.p[2].x = x + w + d;
    poly.p[0].y = poly.p[1].y = y - d * 0.25f;
    poly.p[2].y = poly.p[3].y = y + h + d * 0.25f;
    DrawPolygon2DScaled(&poly, 4, 0x40, -6.0f);
}

/* a rectangle with a colour in each corner */
void DrawGradientBox(const Gradient box) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];

    poly.col = colors;
    poly.p = points;
    poly.tex = uv;
    poly.num = 4;
    ((Argb8 *)poly.col)[0] = box.colors[0];
    ((Argb8 *)poly.col)[1] = box.colors[1];
    ((Argb8 *)poly.col)[2] = box.colors[2];
    ((Argb8 *)poly.col)[3] = box.colors[3];
    ((Argb8 *)poly.col)[0].c[3] *= 1.0;
    ((Argb8 *)poly.col)[1].c[3] *= 1.0;
    ((Argb8 *)poly.col)[2].c[3] *= 1.0;
    ((Argb8 *)poly.col)[3].c[3] *= 1.0;
    poly.p[0].x = poly.p[2].x = box.x;
    poly.p[0].y = poly.p[1].y = box.y;
    poly.p[1].x = poly.p[3].x = poly.p[0].x + box.width;
    poly.p[2].y = poly.p[3].y = poly.p[0].y + box.height;
    DrawTriangle2DScaled(&poly, 2, -15.9f, 0x62);
}
