#include "common.h"
#include "field_draw.h"

extern MovingWindow *D_0023848C;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00241DF0;

void func_001C4148(s32 line) {
    NJS_SPRITE sprite;
    MovingWindow *panel = D_0023848C;
    s32 i;

    sprite.tlist = &D_002397D8;
    sprite.tanim = D_00238370;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    D_00238370[6].texid = 15;
    for (i = 0; i < 6; i++) {
        sprite.p.x = panel->window.x + 24.0f;
        sprite.p.y = panel->window.y + i * 24;
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        D_00238370[6].texid++;
    }
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = panel->window.x;
    sprite.tlist = &D_002397D0;
    sprite.tanim = &D_00241DF0;
    sprite.p.y = panel->window.y + line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}
