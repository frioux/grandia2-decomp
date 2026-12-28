#include "common.h"
#include "field_draw.h"

extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM D_002410E0[];
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

/* a time in seconds as h:mm:ss */
void func_001B4E10(s32 time, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.ang = 0;
    sprite.tanim = D_002410E0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.y = y;
    sprite.p.z = 0.0f;
    sprite.p.x = x;
    if (time >= 3600) {
        {
            s32 hours = time / 3600;

            func_001BE7E0(hours, &sprite, -16.0f, 0, 3);
        }
        DrawSprite2D(&sprite, 19, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x = x + 48.0f;
    }
    if (time >= 60) {
        if (time >= 3600) {
            func_001BE7E0(time / 60 % 60, &sprite, -16.0f, 2, 2);
        } else {
            func_001BE7E0(time / 60 % 60, &sprite, -16.0f, 0, 2);
        }
        DrawSprite2D(&sprite, 19, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 36.0f;
    }
    func_001BE7E0(time % 60, &sprite, -16.0f, 2, 2);
}
