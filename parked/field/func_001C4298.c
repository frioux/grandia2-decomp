/* Score about 120-370: the multiply by 24 and the sprite stores use other registers and order. */
#include "common.h"
#include "field_draw.h"

extern MovingWindow *D_0023848C;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00241DF0;

void func_001C4298(s32 line) {
    NJS_SPRITE sprite;
    f32 x;
    f32 y;

    x = D_0023848C[3].window.x;
    y = D_0023848C[3].window.y;
    sprite.tlist = &D_002397D8;
    sprite.tanim = D_00238370;
    sprite.p.y = y;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 24.0f;
    D_00238370[9].texid = 25;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    D_00238370[9].texid++;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = x;
    sprite.tlist = &D_002397D0;
    sprite.tanim = &D_00241DF0;
    sprite.p.y = y + line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}
