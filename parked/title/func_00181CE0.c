// Parked: score 295. The store of the angle and two address loads are scheduled earlier on the disc.
#include "common.h"
#include "field_draw.h"

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb181CE0;

extern NJS_TEXLIST D_00187C60;
extern NJS_TEXANIM D_0018C180;
extern s32 D_0018F070;

void func_00181CE0(void) {
    if (!(**(s32 **)0x104018 & 1)) {
        Argb181CE0 color;
        NJS_SPRITE sprite;

        sprite.ang = 0;
        sprite.tanim = &D_0018C180;
        sprite.tlist = &D_00187C60;
        sprite.p.x = 177.0f;
        sprite.p.y = 328.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0;
        (*(void (**)(s32))0x100594)(4);
        (*(void (**)(u32, s32))0x10097C)(0xFFFFFFFF, 0x100000);
        D_0018F070 += 4;
        if (D_0018F070 % 360 < 180) {
            color.a = 1.0f;
        } else {
            color.a = (*(f32 (**)(f32))0x101978)(D_0018F070 * 3.141592f / 180.0f) + 1.0f;
        }
        color.b = 1.0f;
        color.g = 1.0f;
        color.r = 1.0f;
        (*(void (**)(Argb181CE0 *))0x100980)(&color);
        (*(void (**)(NJS_SPRITE *, s32, f32, u32))0x100614)(&sprite, 10, -16.0f, 0x22);
        (*(void (**)(s32))0x100594)(0);
    }
}
