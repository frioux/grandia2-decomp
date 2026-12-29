#include "common.h"
#include "slots.h"

typedef struct {
    f32 v[29];
} Prim181460;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode titleScreenScale[];
extern s32 titleScreenScaleIndex;

void DrawScrollScaledSpriteY(Prim181460 *src) {
    Prim181460 prim = *src;
    prim.v[11] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[13] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[5] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[16] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[12] *= titleScreenScale[titleScreenScaleIndex].bottom;
    prim.v[14] *= titleScreenScale[titleScreenScaleIndex].bottom;
    prim.v[6] *= titleScreenScale[titleScreenScaleIndex].bottom;
    prim.v[17] *= titleScreenScale[titleScreenScaleIndex].bottom;
    (*(void (**)(Prim181460 *))njDrawScrollSlot)(&prim);
}
