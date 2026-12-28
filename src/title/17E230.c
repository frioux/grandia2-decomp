#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern NJS_TEXLIST titleTextTexList;
extern NJS_TEXANIM D_0018CE78;
extern void func_00181A08(NJS_SPRITE *, s32, f32, u32);

void func_0017E230(void) {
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
        func_00181A08(&sprite, 0, -16.0f, 0x20);
    }
    anim.texid = 4;
    sprite.p.x = 200.0f;
    sprite.p.y = 248.0f;
    func_00181A08(&sprite, 0, -16.0f, 0x20);
}
