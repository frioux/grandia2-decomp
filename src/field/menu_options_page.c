/* Menu: the options page, the play time and faces shared by pages. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    NJS_TEXANIM anim[3];
} PageAnims;

typedef struct {
    s32 length[4][2];
} Lengths;

extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow gMenuOptionsWindowPlace;
extern PageAnims gMenuOptionsPageAnims;
extern Lengths gMenuOptionsChoiceLengths;
extern NJS_TEXANIM gMenuNumberAnim[];
extern s32 gMenuOptionsCursor;
extern s32 gMenuOptionValues[4];
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern NJS_TEXLIST gMenuTexList;
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern NJS_TEXANIM gMenuFaceAnim;
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXANIM gMenuFaceIconAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuSmallDigitAnim[];
extern u32 gSaveCardPort;

/* the page's one window */
void MenuOptionsDrawWindows(void) {
    MenuWindow window = gMenuOptionsWindowPlace;

    MenuDrawWindow(&window, 0);
}

/* the four options, each with its choices and the chosen one marked */
void MenuOptionsDrawPage(void) {
    MenuWindow window = gMenuOptionsWindowPlace;
    PageAnims anims = gMenuOptionsPageAnims;
    Lengths lengths = gMenuOptionsChoiceLengths;
    s32 row = gMenuOptionsCursor;
    s32 i;
    MenuDrawCell(gMenuNumberAnim, 32, window.x + 88.0f, window.y + 16.0f);
    if (row == 0) {
        MenuDrawCell(gMenuNumberAnim, 32, window.x + 375.0f, window.y + 324.0f);
    }
    MenuDrawScreenIcon(7, 32.0f, 40.0f);
    MenuDrawTextCell(anims.anim, 1, 70.0f, 44.0f);
    anims.anim[2].texid = 1;
    for (i = 0; i < 4; i++) {
        MenuDrawTextCell(anims.anim, 2, window.x + 8.0f, (window.y + 16.0f) + (i * 72.0f));
        anims.anim[2].texid++;
        MenuDrawTextCell(anims.anim, 2, window.x + 8.0f, (window.y + 40.0f) + (i * 72.0f));
        anims.anim[2].texid++;
        MenuDrawTextCell(anims.anim, 2, window.x + 280.0f, (window.y + 28.0f) + (i * 72.0f));
        anims.anim[2].texid++;
        MenuDrawHighlightBar((window.x + 280.0f) + (gMenuOptionValues[i] * (12 * (lengths.length[i][0] + 1))), (window.y + 28.0f) + (i * 72), lengths.length[i][gMenuOptionValues[i]] * 12, 24);
    }
    MenuDrawHighlightBar(window.x + 8.0f, window.y + 16.0f + row * 72, 192, 48);
}

/* a time in seconds as h:mm:ss */
void MenuDrawPlayTime(s32 time, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.ang = 0;
    sprite.tanim = gMenuNumberAnim;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.y = y;
    sprite.p.z = 0.0f;
    sprite.p.x = x;
    if (time >= 3600) {
        {
            s32 hours = time / 3600;

            MenuDrawNumber(hours, &sprite, -16.0f, 0, 3);
        }
        DrawSprite2D(&sprite, 19, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x = x + 48.0f;
    }
    if (time >= 60) {
        if (time >= 3600) {
            MenuDrawNumber(time / 60 % 60, &sprite, -16.0f, 2, 2);
        } else {
            MenuDrawNumber(time / 60 % 60, &sprite, -16.0f, 0, 2);
        }
        DrawSprite2D(&sprite, 19, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 36.0f;
    }
    MenuDrawNumber(time % 60, &sprite, -16.0f, 2, 2);
}

/* a member's small face, name icon and level */
void MenuDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 icon, s32 value) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = gMenuFaceAnim;

    anim.texid = icon;
    sprite.tlist = &msgFaceTexList;
    sprite.tanim = &anim;
    sprite.sy = sprite.sx = 0.5f;
    sprite.p.x = pos.x;
    sprite.p.y = pos.y;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuFaceIconAnim;
    sprite.p.x += 52.0f;
    sprite.p.y += 8.0f;
    DrawSprite2D(&sprite, icon, -15.9f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSmallLabelAnim;
    sprite.p.y += 24.0f;
    DrawSprite2D(&sprite, 6, -15.9f, 0x22);
    sprite.tanim = gMenuSmallDigitAnim;
    sprite.p.x += 36.0f;
    sprite.p.y -= 1.0f;
    MenuDrawNumber(value, &sprite, -15.8f, 1, 2);
}

/* colours the port's light while the card is in use, or puts it out */
void MenuCardBeepSet(s32 lit) {
    u8 color[4];
    u32 mode;

    mode = gSaveCardPort;
    if (lit == 0) {
        color[0] = 0;
        color[1] = 0;
    } else {
        color[0] = 0xD0;
        color[1] = 0x80;
    }
    color[2] = 0;
    color[3] = 0;
    switch (mode) {
    case 0:
        func_0025ECF8(1, color);
        break;
    case 1:
        func_0025ECF8(2, color);
        break;
    case 2:
        func_0025ECF8(7, color);
        break;
    case 3:
        func_0025ECF8(8, color);
        break;
    case 4:
        func_0025ECF8(13, color);
        break;
    case 5:
        func_0025ECF8(14, color);
        break;
    case 6:
        func_0025ECF8(19, color);
        break;
    case 7:
        func_0025ECF8(20, color);
        break;
    }
}
