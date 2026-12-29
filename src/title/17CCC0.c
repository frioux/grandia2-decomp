#include "common.h"
#include "field_draw.h"

extern NJS_TEXLIST titleCardTexList;
extern NJS_TEXLIST titleTextTexList;
extern NJS_TEXANIM D_0018C0F0;
extern NJS_TEXANIM D_0018CDF0;
extern NJS_TEXANIM D_0018D3C8;
extern NJS_TEXANIM D_0018D4F8;
extern void DrawNumber(s32, NJS_SPRITE *, f32, s32, u8);
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

void CardDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 id, s32 value) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_0018CDF0;

    anim.texid = id;
    sprite.tlist = &titleTextTexList;
    sprite.tanim = &anim;
    sprite.sx = 0.5f;
    sprite.sy = 0.5f;
    sprite.p.x = pos.x;
    sprite.ang = 0;
    sprite.p.z = 0;
    sprite.p.y = pos.y;
    DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &D_0018C0F0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x += 52.0f;
    sprite.p.y += 8.0f;
    DrawSprite2D(&sprite, id, -15.9f, 0x22);
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &D_0018D4F8;
    sprite.p.y += 24.0f;
    DrawSprite2D(&sprite, 6, -15.9f, 0x22);
    sprite.tanim = &D_0018D3C8;
    sprite.p.x += 36.0f;
    DrawNumber(value, &sprite, -15.8f, 1, 2);
}
