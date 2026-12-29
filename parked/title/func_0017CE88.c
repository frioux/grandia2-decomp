// Parked: score 2186 (the whole function, same size). Register choices and the order of a few stores differ.
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef union  {
    s32 all;
    u8 c[4];
} Argb8;
typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    s32 unk14;
    s32 unk18;
} Window;
typedef struct  {
    Window w[4];
} Windows;
typedef struct  {
    s32 state;
    s32 unk4;
    u32 time;
    u8 unkC[0x20];
    u8 members;
    s8 level[8];
    u8 away;
    u8 unk36[6];
} Save;
typedef struct  {
    s32 line;
    s32 column;
    s32 slot;
} Cursor;
extern Windows D_0018CE08;
extern Cursor D_00187C70;
extern s32 D_00187B64;
extern volatile s32 gMenuFrame;
extern volatile s32 gCardScreenPhase;
extern Save *gCardFileList;
extern s32 gCardListTop;
extern NJS_TEXLIST titleCardTexList;
extern NJS_TEXLIST titleCardTextTexList;
extern NJS_TEXANIM D_0018BF60[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern u8 *CardPortInfo(s32 index);
extern void CardDrawCellColumn(s32 x, s32 y);
extern void CardSortByRank(s32 count, s32 *order);
extern void CardDrawPlayTime(s32 time, f32 x, f32 y);
extern void CardDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 id, s32 value);
extern void MenuDrawWindow(Window *win, s32 kind);
extern void MenuDrawWindowDivider(Window *win, s32 kind);
extern void DrawNumber(s32 value, NJS_SPRITE *pos, s32 kind, s32 width, f32 z);
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, s32 attr, f32 pri);
extern void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
extern void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void func_00182AB8(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);

inline static void InitPoly(NJS_POINT2COL *poly, NJS_POINT2 *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->num = 4;
    poly->tex = tex;
}

void TitleDrawLoadScreen(void) {
    NJS_SPRITE sprite;
    Windows windows = D_0018CE08;
    s32 list[4];
    NJS_POINT2 pos;
    NJS_POINT2COL poly;
    Argb8 colors[4];
    u32 uv[4];
    u8 *entry;
    s32 pad;
    s32 line;
    s32 column = D_00187C70.column;
    NJS_POINT2 points[4];
    s32 slot;
    u32 time;
    s32 kind;
    s32 state;
    s32 i;
    s32 n;
    s32 value;
    s32 id;
    line = D_00187C70.line;
    slot = D_00187C70.slot;
    pad = D_00187B64;
    gMenuFrame++;
    sprite.tanim = D_0018BF60;
    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    MenuDrawWindow(&windows.w[0], 0);
    MenuDrawWindowDivider(&windows.w[1], 0);
    MenuDrawWindowDivider(&windows.w[2], 0);
    MenuDrawWindowDivider(&windows.w[3], 0);
    MenuDrawScreenIcon(8, 32.0f, 40.0f);
    MenuDrawTextCell(70.0f, 44.0f, D_0018BF60, 1);
    poly.col = colors;
    poly.p = points;
    poly.num = 4;
    poly.tex = uv;
    ((Argb8 *) poly.col)[0].all = 0x80000040;
    ((Argb8 *) poly.col)[1].all = 0x80000040;
    ((Argb8 *) poly.col)[2].all = 0x80000040;
    ((Argb8 *) poly.col)[3].all = 0x80000040;
    ((Argb8 *) poly.col)[0].c[3] *= 1.0;
    ((Argb8 *) poly.col)[1].c[3] *= 1.0;
    ((Argb8 *) poly.col)[2].c[3] *= 1.0;
    ((Argb8 *) poly.col)[3].c[3] *= 1.0;
    for (i = 0; i < 2; i++) {
        if (slot != i) {
            f32 x = (((i >> 1) * 0x60) + (((i & 1) * 0x20) + 4)) + 0xA0;
            poly.p[2].y = 66.0f;
            poly.p[1].y = 42.0f;
            poly.p[0].y = 42.0f;
            poly.p[3].y = 66.0f;
            poly.p[0].x = x;
            poly.p[2].x = x;
            poly.p[1].x = (poly.p[3].x = x + 21.0f);
            DrawTriangle2DScaled(&poly, 2, 0x62, -15.9f);
        }
    }
    for (i = 0; i < 2; i++) {
        func_00182AB8((i == 0) ? (7) : (1), ((((i >> 1) * 0x60) + 0xE4) + ((i & 1) * 0x20)) - 0x40, 42.0f);
    }
    MenuDrawTextCell(windows.w[0].x + 24.0f, windows.w[0].y + 4.0f, D_0018BF60, 3);
    MenuDrawTextCell((windows.w[0].x + 154.0f) + 24.0f, windows.w[0].y + 4.0f, D_0018BF60, 0xA);
    MenuDrawTextCell(windows.w[0].x + 336.0f, windows.w[0].y + 4.0f, D_0018BF60, 4);
    MenuDrawTextCell((((windows.w[0].x + 336.0f) + 70.0f) + 48.0f) - 8.0f, windows.w[0].y + 6.0f, D_0018BF60, 0xD);
    MenuDrawTextCell((((windows.w[0].x + 336.0f) + 98.0f) + 108.0f) - 8.0f, windows.w[0].y + 6.0f, D_0018BF60, 0xD);
    sprite.p.x = ((windows.w[0].x + 336.0f) + 132.0f) - 72.0f;
    sprite.p.y = windows.w[0].y + 4.0f;
    entry = CardPortInfo(slot);
    sprite.tlist = &titleCardTexList;
    sprite.tanim = gMenuDigitAnim;
    DrawNumber((*((u16 *) (entry + 0x26))) >> 1, &sprite, 2, 4, -16.0f);
    sprite.p.x += 28.0f;
    DrawSprite2D(&sprite, 0xC, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    DrawNumber((*((u16 *) (entry + 0x22))) >> 1, &sprite, 2, 4, -16.0f);
    sprite.tanim = D_0018BF60;
    sprite.tlist = &titleCardTextTexList;
    D_0018BF60[8].texid = 4;
    if (gCardScreenPhase != 0) {
        if (gCardScreenPhase < 3) {
            CardDrawCellColumn(windows.w[0].x + 72.0f, (windows.w[0].y + 48.0f) + 12.0f);
        }
        return;
    }
    state = gCardFileList->state;
    if (((u32) (state - 1)) < 2) {
        CardDrawCellColumn(windows.w[0].x + 72.0f, (windows.w[0].y + 48.0f) + 12.0f);
        MenuDrawCell(windows.w[0].x + 480.0f, (windows.w[0].y + 312.0f) - 4.0f, gMenuDigitAnim, 0x20);
        MenuDrawTextCell(windows.w[0].x + 432.0f, (windows.w[0].y + 312.0f) - 4.0f, D_0018BF60, 0xC);
    } else
        if ((state == 0xFFFFFF01) || (state == 0xFFFFFF03)) {
        CardDrawCellColumn(windows.w[0].x + 72.0f, (windows.w[0].y + 48.0f) + 12.0f);
        if (gCardScreenPhase == 0) {
            MenuDrawCell((windows.w[0].x - 24.0f) - __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 0);
            MenuDrawCell(((windows.w[0].x + windows.w[0].width) - 12.0f) + __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 1);
        }
    } else {
        if (gCardFileList[line].state == 0) {
            sprite.p.x = windows.w[0].x + 24.0f;
            sprite.p.y = windows.w[0].y + 216.0f;
            DrawSprite2D(&sprite, 7, -16.0f, 0x22);
        }
        kind = pad & 0xF0;
        for (i = 0; i < 6; i++) {
            sprite.tlist = &titleCardTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.x = windows.w[0].x;
            if ((pad & 0xF) == 1) {
                sprite.p.y = (windows.w[0].y + 48.0f) + ((f32) (i * 0x48));
            } else {
                do {
                    sprite.p.y = (windows.w[0].y + 48.0f) + ((f32) (i * 0x18));
                }
                while (0);
            }
            DrawNumber((gCardListTop + i) + 1, &sprite, 1, 2, -16.0f);
            DrawSprite2D(&sprite, 0x13, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            sprite.tlist = &titleCardTextTexList;
            sprite.tanim = D_0018BF60;
            DrawSprite2D(&sprite, 8, -16.0f, 0x22);
            if (gCardFileList[gCardListTop + i].state == 0) {
                time = gCardFileList[gCardListTop + i].time / 30;
                sprite.p.y = (((pad & 0xF) == 1) ? ((f32) (i * 0x48)) : ((f32) (i * 0x18))) + (windows.w[0].y + 48.0f);
                CardDrawPlayTime(time, (windows.w[0].x + 456.0f) + 12.0f, sprite.p.y);
            }
            if (((pad & 0xF) == 1) && (i > 0)) {
                break;
            }
            D_0018BF60[8].texid++;
        }
        if ((pad & 0xF) == 1) {
            MenuDrawHighlightBar(0x240, 0x48, windows.w[0].x, (windows.w[0].y + 48.0f) + ((f32) ((line - gCardListTop) * 0x48)));
        } else {
            MenuDrawHighlightBar(0x240, 0x18, windows.w[0].x, (windows.w[0].y + 48.0f) + ((f32) ((line - gCardListTop) * 0x18)));
        }
        sprite.tlist = &titleCardTextTexList;
        sprite.tanim = D_0018BF60;
        if (kind == 0x10) {
            MenuDrawTextCell(windows.w[0].x, (windows.w[0].y + 312.0f) - 4.0f, D_0018BF60, 9);
            if (pad == 0xE810) {
                MenuDrawTextCell(windows.w[0].x + 432.0f, (windows.w[0].y + 312.0f) - 4.0f, D_0018BF60, 6);
                MenuDrawHighlightBar((column != 0) ? (0x18) : (0x24), 0x18, (windows.w[0].x + 432.0f) + ((f32) (column * 0x30)), (windows.w[0].y + 312.0f) - 4.0f);
            } else {
                MenuDrawTextCell(windows.w[0].x + 384.0f, (windows.w[0].y + 312.0f) - 4.0f, D_0018BF60, 6);
                MenuDrawHighlightBar((column != 0) ? (0x18) : (0x24), 0x18, (windows.w[0].x + 384.0f) + ((f32) (column * 0x30)), (windows.w[0].y + 312.0f) - 4.0f);
            }
        } else {
            MenuDrawTextCell(windows.w[0].x, (windows.w[0].y + 312.0f) - 4.0f, D_0018BF60, 9);
        }
        if ((pad == 0xE800) || (pad == 0xE810)) {
            Save *save = &gCardFileList[line];
            time = save->time / 30;
            n = 0;
            for (i = 0; i < 8; i++) {
                if (((save->members >> (7 - i)) & 1) && (!((save->away >> (7 - i)) & 1))) {
                    list[n++] = i;
                }
            }
        } else {
            sprite.p.x = windows.w[0].x + 24.0f;
            sprite.p.y = windows.w[0].y + 264.0f;
            DrawSprite2D(&sprite, 5, -16.0f, 0x22);
        }
        if (n != 0) {
            CardDrawPlayTime(time, (windows.w[0].x + 456.0f) + 12.0f, windows.w[0].y + 216.0f);
        }
        CardSortByRank(n, list);
        for (i = 0; i < n; i++) {
            if ((pad == 0xE800) || (pad == 0xE810)) {
                id = list[i];
                value = gCardFileList[line].level[id];
            }
            pos.x = (windows.w[0].x + 48.0f) + (i * 132.0f);
            pos.y = windows.w[0].y + 240.0f;
            CardDrawFaceLevel(pos, i, id, value);
        }
        MenuDrawCell((windows.w[0].x - 24.0f) - __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 0);
        MenuDrawCell(((windows.w[0].x + windows.w[0].width) - 12.0f) + __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 1);
    }
}
