#include "common.h"
#pragma cc 991111-01
#include "field_draw.h"

typedef struct {
    MenuWindow window[4];
} Windows;

typedef union {
    u32 argb;
    struct {
        u8 b;
        u8 g;
        u8 r;
        u8 a;
    } c;
} Color;

typedef struct {
    f32 x, y, width, height;
    u32 color[4];
} Gradient;

typedef struct {
    u8 pad0[8];
    u32 exp;
    u32 next;
} Info;

typedef struct {
    u8 pad0[0x22];
    u16 unk22;
    u8 pad24[2];
    u16 unk26;
} Record;

extern Windows D_00240B50;
extern s32 gMenuState[];
extern s32 gMenuCardStep;
extern u8 D_002373E0;
extern NJS_TEXANIM gMenuColumnCell[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXLIST gMenuTexList;
extern u16 gMenuPage;
extern s32 *gMenuSaveList;
extern s32 D_0024681C;
extern s32 D_00246820;
extern s32 D_00246824;
extern void MsgPlaySound(s32 sound);
extern void func_001B51A8(s32 lit);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void func_001BBDF8(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern void MenuDrawGradientBox(Gradient *gradient);
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern Info *McGetWork(s32 member);
extern Record *func_002066E8(s32 member);

void MenuCardDrawWindows(void) {
    NJS_SPRITE sprite;
    Windows windows = D_00240B50;
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Color colors[4];
    u8 uv[0x10];
    Gradient gauge;
    s32 member;
    s32 choice;
    Info *info;
    Record *record;
    f32 ratio;
    s32 i;

    choice = gMenuState[0xC4 / 4];
    member = gMenuState[0xC8 / 4];
    D_00246820++;
    if (D_00246824 != 0 && D_00246820 >= 15) {
        func_001B51A8(0);
        D_00246824 = 0;
    }
    info = McGetWork(member);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuColumnCell;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    MenuDrawScreenIcon(8, 32.0f, 40.0f);
    MenuDrawTextCell(gMenuColumnCell, 1, 70.0f, 44.0f);
    poly.p = points;
    poly.col = colors;
    poly.tex = uv;
    poly.num = 4;
    ((Color *)poly.col)[0].argb = 0x80000040;
    ((Color *)poly.col)[1].argb = 0x80000040;
    ((Color *)poly.col)[2].argb = 0x80000040;
    ((Color *)poly.col)[3].argb = 0x80000040;
    ((Color *)poly.col)[0].c.a *= 1.0;
    ((Color *)poly.col)[1].c.a *= 1.0;
    ((Color *)poly.col)[2].c.a *= 1.0;
    ((Color *)poly.col)[3].c.a *= 1.0;
    for (i = 0; i < 2; i++) {
        if (member != i) {
            s32 x;
            s32 y;

            x = (i >> 1) * 96;
            y = (i & 1) * 32 + 4;
            poly.p[0].x = poly.p[2].x = x + y + 160;
            poly.p[0].y = poly.p[1].y = 42.0f;
            poly.p[1].x = poly.p[3].x = poly.p[0].x + 21.0f;
            poly.p[2].y = poly.p[3].y = 66.0f;
            DrawTriangle2DScaled(&poly, 2, -15.9f, 0x62);
        }
    }
    for (i = 0; i < 2; i++) {
        s32 x;
        s32 y;

        x = (i >> 1) * 96 + 228;
        func_001BBDF8(i == 0 ? 7 : 1, (i & 1) * 32 + x - 64, 42.0f);
    }
    MenuDrawTextCell(gMenuColumnCell, 3, windows.window[0].x + 24.0f, windows.window[0].y + 4.0f);
    MenuDrawTextCell(gMenuColumnCell, 10, windows.window[0].x + 154.0f + 24.0f, windows.window[0].y + 4.0f);
    MenuDrawTextCell(gMenuColumnCell, 4, windows.window[0].x + 336.0f, windows.window[0].y + 4.0f);
    MenuDrawTextCell(gMenuColumnCell, 13, windows.window[0].x + 336.0f + 70.0f + 48.0f - 8.0f, windows.window[0].y + 6.0f);
    MenuDrawTextCell(gMenuColumnCell, 13, windows.window[0].x + 336.0f + 98.0f + 108.0f - 8.0f, windows.window[0].y + 6.0f);
    sprite.p.x = windows.window[0].x + 336.0f + 132.0f - 72.0f;
    sprite.p.y = windows.window[0].y + 4.0f;
    record = func_002066E8(member);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuDigitAnim;
    MenuDrawNumber(record->unk26 >> 1, &sprite, -16.0f, 2, 4);
    sprite.p.x += 28.0f;
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(record->unk22 >> 1, &sprite, -16.0f, 2, 4);
    if ((gMenuPage & 0xF0) == 0x10 || (gMenuPage & 0xF0) == 0x20) {
        MenuDrawTextCell(gMenuColumnCell, 9, windows.window[0].x, windows.window[0].y + 312.0f - 4.0f);
        if (gMenuPage == 0xE810) {
            MenuDrawTextCell(gMenuColumnCell, 6, windows.window[0].x + 432.0f, windows.window[0].y + 312.0f - 4.0f);
            MenuDrawHighlightBar(windows.window[0].x + 432.0f + choice * 48, windows.window[0].y + 312.0f - 4.0f, choice ? 0x18 : 0x24, 0x18);
        } else {
            MenuDrawTextCell(gMenuColumnCell, 6, windows.window[0].x + 384.0f, windows.window[0].y + 312.0f - 4.0f);
            MenuDrawHighlightBar(windows.window[0].x + 384.0f + choice * 48, windows.window[0].y + 312.0f - 4.0f, choice ? 0x18 : 0x24, 0x18);
        }
    } else if (gMenuCardStep == 0) {
        if (*gMenuSaveList != 1 && *gMenuSaveList != 2 && *gMenuSaveList != 4 && *gMenuSaveList != 3) {
            MenuDrawTextCell(gMenuColumnCell, 9, windows.window[0].x, windows.window[0].y + 312.0f - 4.0f);
            if (!(gMenuPage & 2)) {
                MenuDrawCell(gMenuDigitAnim, 30, windows.window[0].x + 480.0f, windows.window[0].y + 312.0f - 4.0f);
                MenuDrawTextCell(gMenuColumnCell, 12, windows.window[0].x + 432.0f, windows.window[0].y + 312.0f - 4.0f);
            }
        } else if (*gMenuSaveList == 3) {
            MenuDrawTextCell(gMenuColumnCell, 9, windows.window[0].x, windows.window[0].y + 312.0f - 4.0f);
        }
    } else if (D_002373E0 != 0 && gMenuCardStep != 6 && gMenuCardStep != 7 && *gMenuSaveList != 4 && *gMenuSaveList != 1) {
        info->exp = info->next < info->exp ? info->next : info->exp;
        ratio = (f32)info->exp / (f32)info->next;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        }
        if (D_002373E0 == 1 && ratio != 1.0f) {
            D_002373E0 = 2;
            D_0024681C = 0;
        }
        if (D_002373E0 == 2) {
            gauge.x = windows.window[0].x;
            gauge.y = windows.window[0].y + 312.0f - 6.0f;
            gauge.width = windows.window[0].width * ratio;
            gauge.height = 30.0f;
            gauge.color[0] = 0x80800000;
            gauge.color[1] = 0x80800000;
            gauge.color[2] = 0x80804000;
            gauge.color[3] = 0x80804000;
            MenuDrawGradientBox(&gauge);
            sprite.p.x = windows.window[0].x + 336.0f + 144.0f;
            sprite.p.y = windows.window[0].y + 312.0f - 4.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            MenuDrawNumber(ratio * 100.0f, &sprite, -16.0f, 1, 3);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            MenuDrawNumber(100, &sprite, -16.0f, 1, 3);
            if (ratio == 1.0) {
                D_0024681C++;
            }
            if (D_0024681C >= 2) {
                MsgPlaySound(2);
                D_00246824 = 1;
                D_00246820 = 0;
                func_001B51A8(1);
                D_002373E0 = 0;
            }
        }
    }
    MenuDrawWindow(&windows.window[0], 0);
    MenuDrawWindowDivider(&windows.window[1], 0);
    MenuDrawWindowDivider(&windows.window[2], 0);
    MenuDrawWindowDivider(&windows.window[3], 0);
}
