#include "common.h"
#include "field_draw.h"

#define njDrawTriangle2D (((void (**)(NJS_POINT2COL *, s32, f32, u32))0x100648)[0])

/* a screen-scaled triangle, drawn again around itself to thicken it */
void func_001BE1D8(NJS_POINT2COL *poly, s32 thick, f32 pri, f32 offset) {
    NJS_POINT2 points[4];
    f32 sx = gScreenScale[gScreenScaleIndex].x;
    f32 sy = gScreenScale[gScreenScaleIndex].y;
    NJS_POINT2 *source = poly->p;
    s32 i;

    for (i = 0; i < 4; i++) {
        points[i].x = source[i].x * sx;
        points[i].y = source[i].y * sy;
    }
    poly->p = points;
    for (i = 0; i < 2; i++) {
        points[i].x += offset;
    }
    njDrawTriangle2D(poly, 2, pri, 0x80000062);
    if (thick != 0) {
        for (i = 0; i < 4; i++) {
            points[i].x += 1.0f;
        }
        njDrawTriangle2D(poly, 2, pri, 0x80000062);
        for (i = 0; i < 4; i++) {
            points[i].y += 1.0f;
        }
        njDrawTriangle2D(poly, 2, pri, 0x80000062);
        for (i = 0; i < 4; i++) {
            points[i].x -= 1.0f;
        }
        njDrawTriangle2D(poly, 2, pri, 0x80000062);
    }
    poly->p = source;
}
