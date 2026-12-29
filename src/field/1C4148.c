#include "common.h"
#include "field_draw.h"

extern MovingWindow *gMovingWindows;
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuArrowAnim;

void ShopDrawMenuChoices(s32 line) {
    NJS_SPRITE sprite;
    MovingWindow *panel = gMovingWindows;
    s32 i;

    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    gShopTextAnim[6].texid = 15;
    for (i = 0; i < 6; i++) {
        sprite.p.x = panel->window.x + 24.0f;
        sprite.p.y = panel->window.y + i * 24;
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        gShopTextAnim[6].texid++;
    }
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = panel->window.x;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.p.y = panel->window.y + line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}
