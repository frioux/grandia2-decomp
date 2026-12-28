/* Score 150: same size; the order of the loads and multiplies differs. */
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
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].y;
    f32 x1 = quad->x1;
    f32 x2 = quad->x2;
    f32 y1 = quad->y1;
    f32 y2 = quad->y2;
    quad->x1 = x1 * x;
    quad->x2 = x2 * x;
    quad->y2 = y2 * y;
    quad->y1 = y1 * y;
    (*(void (**)(QuadTexture *, f32))njSetScreenSlot)(quad, pri);
}
