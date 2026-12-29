#include "common.h"
#include "field_draw.h"

/* draws a sprite whose place and size are for a 640 by 480 screen */
void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
    copy.p.y *= gScreenScale[gScreenScaleIndex].spriteY;
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
    njDrawSprite2D(&copy, n, pri, attr);
}
