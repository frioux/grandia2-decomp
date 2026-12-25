#include "common.h"
#include "field_draw.h"

void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out) {
    f32 x;
    f32 y;

    (*(void (**)(void *, void *, NJS_POINT2 *))0x10083C)(a, b, out);
    x = gScreenScale[gScreenScaleIndex].x;
    y = gScreenScale[gScreenScaleIndex].spriteY;
    out->x /= x;
    out->y /= y;
}
