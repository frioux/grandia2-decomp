/* Score 30: one lwc1 is loaded in another order. */
#include "common.h"
#include "field_draw.h"

void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;
//{
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
    copy.p.y *= gScreenScale[gScreenScaleIndex].spriteY;
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
//|
    {
        ScreenScale *scale = &gScreenScale[gScreenScaleIndex];
//P
        copy.p.x *= scale->x;
        copy.sx *= scale->x;
        copy.p.y *= scale->spriteY;
        copy.sy *= scale->spriteY;
//E
    }
//|
    {
        ScreenScale *scale = &gScreenScale[gScreenScaleIndex];
//P
        f32 px = copy.p.x;
        f32 sx = copy.sx;
        f32 py = copy.p.y;
        f32 sy = copy.sy;
        f32 kx = scale->x;
        f32 ky = scale->spriteY;
//E
//P
        copy.p.x = px * kx;
        copy.sx = sx * kx;
        copy.p.y = py * ky;
        copy.sy = sy * ky;
//E
    }
//|
//P
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
    copy.p.y = gScreenScale[gScreenScaleIndex].spriteY * copy.p.y;
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
//E
//}
    njDrawSprite2D(&copy, n, pri, attr);
}
