/* Score 60: one `daddu a1,sp,zero` sits a slot early in the first call. */
#include "common.h"
#include "field_draw.h"

extern NJS_TEXLIST D_002397D0;
extern NJS_TEXANIM D_002410E0[];
//{
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
#define CALL(p, v, s, a, d) func_001BE7E0(v, s, p, a, d)
//|
extern void func_001BE7E0(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
#define CALL(p, v, s, a, d) func_001BE7E0(v, p, s, a, d)
//|
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, s32 arg2, f32 pri, u8 digits);
#define CALL(p, v, s, a, d) func_001BE7E0(v, s, a, p, d)
//|
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);
#define CALL(p, v, s, a, d) func_001BE7E0(v, s, a, d, p)
//}

/* a time in seconds as h:mm:ss */
void func_001B4E10(s32 time, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &D_002397D0;
    sprite.ang = 0;
    sprite.tanim = D_002410E0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.y = y;
    sprite.p.z = 0.0f;
    sprite.p.x = x;
    if (time >= 3600) {
        CALL(-16.0f, time / 3600, &sprite, 0, 3);
        DrawSprite2D(&sprite, 19, -16.0f, 0x22);
        do {
            sprite.p.x += 12.0f;
        } while (0);
    } else {
        sprite.p.x = x + 48.0f;
    }
    if (time >= 60) {
        if (time >= 3600) {
            CALL(-16.0f, time / 60 % 60, &sprite, 2, 2);
        } else {
            CALL(-16.0f, time / 60 % 60, &sprite, 0, 2);
        }
        DrawSprite2D(&sprite, 19, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 36.0f;
    }
    CALL(-16.0f, time % 60, &sprite, 2, 2);
}
