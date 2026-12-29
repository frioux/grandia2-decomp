#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} QuadTexture;

void DrawQuadTexture(QuadTexture *quad, f32 pri) {
    quad->x1 *= gScreenScale[gScreenScaleIndex].x;
    quad->x2 *= gScreenScale[gScreenScaleIndex].x;
    quad->y1 *= gScreenScale[gScreenScaleIndex].y;
    quad->y2 *= gScreenScale[gScreenScaleIndex].y;
    /* pri is not passed on: it is still in its register. */
    (*(void (**)(QuadTexture *))njSetScreenSlot)(quad);
}
