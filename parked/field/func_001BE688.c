/* Score 220: same size; the order of the loads and multiplies differs. */
#include "common.h"
#include "field_draw.h"

void func_001BE4E0(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    njDrawSprite2D(&copy, n, pri, attr);
}

void func_001BE548(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

//P
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
    copy.p.y *= gScreenScale[gScreenScaleIndex].spriteY;
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
//E
    njDrawSprite2D(&copy, n, pri, attr);
}

void func_001BE608(void *a, void *b, NJS_POINT2 *out) {
    f32 x;
    f32 y;

    (*(void (**)(void *, void *, NJS_POINT2 *))0x10083C)(a, b, out);
    x = gScreenScale[gScreenScaleIndex].x;
    y = gScreenScale[gScreenScaleIndex].spriteY;
    out->x /= x;
    out->y /= y;
}

typedef struct {
    s32 unk0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} QuadTexture;

void func_001BE688(QuadTexture *quad, f32 pri) {
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].y;

    quad->x2 *= x;
    quad->y2 *= y;
    quad->x1 *= x;
    quad->y1 *= y;
    (*(void (**)(QuadTexture *, f32))0x100A04)(quad, pri);
}

s32 func_001BE708(s32 value, u8 *digits) {
    s32 rest = value;

    digits[3] = 0;
    digits[2] = 0;
    digits[1] = 0;
    digits[0] = 0;
    if (value >= 1000) {
        do {
            digits[0]++;
            rest -= 1000;
        } while (rest >= 1000);
    }
    while (rest >= 100) {
        digits[1]++;
        rest -= 100;
    }
    while (rest >= 10) {
        digits[2]++;
        rest -= 10;
    }
    digits[3] = rest;
    if (value >= 1000) {
        return 0;
    }
    if (value >= 100) {
        return 1;
    }
    if (value < 10) {
        return 3;
    }
    return 2;
}
