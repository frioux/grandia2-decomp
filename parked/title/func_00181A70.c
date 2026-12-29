// Parked: score 28.
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode titleScreenScale[];
extern s32 titleScreenScaleIndex;

void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    copy.p.x *= titleScreenScale[titleScreenScaleIndex].x;
    copy.sx *= titleScreenScale[titleScreenScaleIndex].x;
    copy.sy *= titleScreenScale[titleScreenScaleIndex].bottom;
    copy.p.y *= titleScreenScale[titleScreenScaleIndex].bottom;
    (*(s32 (**)(NJS_SPRITE *, s32, f32, u32))njDrawSprite2DSlot)(&copy, n, pri, attr);
}
