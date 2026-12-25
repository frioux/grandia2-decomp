#include "common.h"
#include "field_draw.h"

void func_001BE548(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;
//{
    ScreenScale *scale = &gScreenScale[gScreenScaleIndex];
//|
//}
//{
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
//|
    copy.p.x = gScreenScale[gScreenScaleIndex].x * copy.p.x;
//|
    copy.p.x = copy.p.x * scale->x;
//}
//{
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
//|
    copy.sx = gScreenScale[gScreenScaleIndex].x * copy.sx;
//|
    copy.sx = copy.sx * scale->x;
//}
//{
    copy.p.y *= gScreenScale[gScreenScaleIndex].spriteY;
//|
    copy.p.y = gScreenScale[gScreenScaleIndex].spriteY * copy.p.y;
//|
    copy.p.y = copy.p.y * scale->spriteY;
//}
//{
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
//|
    copy.sy = gScreenScale[gScreenScaleIndex].spriteY * copy.sy;
//|
    copy.sy = copy.sy * scale->spriteY;
//}
    njDrawSprite2D(&copy, n, pri, attr);
}
