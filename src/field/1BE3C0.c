#include "common.h"
#include "field_draw.h"
#include "slots.h"

void DrawPolygon2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].y;

        p->x *= x;
        p->y *= y;
        p++;
    }
    njDrawPolygon2D(poly, n, pri, attr);
}

void DrawPolygon2DScaledSpriteY(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].spriteY;

        p->x *= x;
        p->y *= y;
        p++;
    }
    njDrawPolygon2D(poly, n, pri, attr);
}
