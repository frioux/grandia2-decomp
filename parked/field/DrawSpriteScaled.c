/* Score 30: one lwc1 is loaded in another order. */
#include "common.h"
#include "field_draw.h"

void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
    copy.p.y *= gScreenScale[gScreenScaleIndex].spriteY;
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
    njDrawSprite2D(&copy, n, pri, attr);
}
