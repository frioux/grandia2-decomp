#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern NJS_TEXLIST titleTextTexList;
extern NJS_TEXANIM D_0018CE78;
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

void TitleDrawCardWarning(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_0018CE78;
    s32 i;

    (*(void (**)(NJS_TEXLIST *))njSetTextureSlot)(&titleTextTexList);
    sprite.ang = 0;
    sprite.tlist = &titleTextTexList;
    sprite.tanim = &anim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    for (i = 0; i < 4; i++) {
        anim.texid = i;
        sprite.p.x = 68.0f;
        sprite.p.y = 0x80 + i * 0x18;
        DrawSprite2D(&sprite, 0, -16.0f, 0x20);
    }
    anim.texid = 4;
    sprite.p.x = 200.0f;
    sprite.p.y = 248.0f;
    DrawSprite2D(&sprite, 0, -16.0f, 0x20);
}
