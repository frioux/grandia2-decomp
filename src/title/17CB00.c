#include "common.h"
#include "field_draw.h"

extern NJS_TEXLIST titleTexList;
extern NJS_TEXANIM D_0018D130;
extern void func_00181A08(NJS_SPRITE *, s32, f32, u32);
extern void func_00180BE0(s32, NJS_SPRITE *, f32, s32, u8);

void CardDrawPlayTime(s32 time, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &titleTexList;
    sprite.tanim = &D_0018D130;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.y = y;
    sprite.p.z = 0;
    sprite.p.x = x;
    if (time >= 3600) {
        func_00180BE0(time / 3600, &sprite, -16.0f, 0, 3);
        func_00181A08(&sprite, 0x13, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 48.0f;
    }
    if (time >= 60) {
        if (time >= 3600) {
            func_00180BE0(time / 60 % 60, &sprite, -16.0f, 2, 2);
        } else {
            func_00180BE0(time / 60 % 60, &sprite, -16.0f, 0, 2);
        }
        func_00181A08(&sprite, 0x13, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 36.0f;
    }
    func_00180BE0(time % 60, &sprite, -16.0f, 2, 2);
}
