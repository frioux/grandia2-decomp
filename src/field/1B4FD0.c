#include "common.h"
#include "field_draw.h"

extern NJS_TEXANIM D_00240B18;
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM D_00238038[];
extern NJS_TEXANIM D_002414A8[];
extern NJS_TEXANIM D_00241378[];
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);

void MenuDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 icon, s32 value) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_00240B18;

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
    sprite.tanim = D_00238038;
    sprite.p.x += 52.0f;
    sprite.p.y += 8.0f;
    DrawSprite2D(&sprite, icon, -15.9f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_002414A8;
    sprite.p.y += 24.0f;
    DrawSprite2D(&sprite, 6, -15.9f, 0x22);
    sprite.tanim = D_00241378;
    sprite.p.x += 36.0f;
    sprite.p.y -= 1.0f;
    MenuDrawNumber(value, &sprite, 1, 2, -15.8f);
}
