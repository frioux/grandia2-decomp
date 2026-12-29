#include "common.h"
#include "field_draw.h"

extern MovingWindow *gMovingWindows;
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuArrowAnim;

void ShopDrawConfirm(s32 line) {
    NJS_SPRITE sprite;
    f32 x;
    f32 y;

    x = gMovingWindows[3].window.x;
    y = gMovingWindows[3].window.y;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.p.y = y;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 24.0f;
    gShopTextAnim[9].texid = 25;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    gShopTextAnim[9].texid++;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    sprite.sx = 0.75f;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.sy = 0.75f;
    sprite.p.x = x;
    sprite.p.y = y + line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}
