#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
} Sprite;

extern Sprite *D_0018C7D8;
extern NJS_TEXLIST titleTexList;
extern NJS_TEXLIST D_00187C50;
extern NJS_TEXANIM D_0018D050;
extern NJS_TEXANIM D_0018D7F8;
extern NJS_TEXANIM D_0018DE40;
extern void func_00181A08(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);

void func_001828E0(void) {
    D_0018C7D8->x -= 1.0f;
    D_0018C7D8->y -= 1.0f;
    func_00258A78(D_0018C7D8);
}

void func_00182930(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &D_00187C50;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    sprite.p.y = y;
    sprite.tanim = tanim;
    func_00181A08(&sprite, n, -16.0f, 0x22);
}

void func_00182988(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    sprite.p.y = y;
    sprite.tanim = tanim;
    func_00181A08(&sprite, n, -16.0f, 0x22);
}

void func_001829E0(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &titleTexList;
    sprite.ang = 0;
    sprite.tanim = &D_0018D050;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 16.0f;
    sprite.p.z = 0;
    sprite.p.y = y + 16.0f;
    func_00181A08(&sprite, n, -16.0f, 0x22);
}

void func_00182A58(s32 n, f32 x, f32 y, f32 scale) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleTexList;
    sprite.ang = 0;
    sprite.tanim = &D_0018DE40;
    sprite.sx = scale;
    sprite.sy = scale;
    sprite.p.z = 0;
    sprite.p.y = y;
    func_00181A08(&sprite, n, -16.0f, 0x22);
}

void func_00182AB8(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.ang = 0;
    sprite.tlist = &titleTexList;
    sprite.tanim = &D_0018D7F8;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x;
    sprite.p.y = y;
    sprite.p.z = 0;
    if (n < 3 || n == 7) {
        func_00181A08(&sprite, n, -16.0f, 0x22);
    } else {
        func_00181A08(&sprite, n, -15.0f, 0x22);
    }
}
