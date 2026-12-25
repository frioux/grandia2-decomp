#include "common.h"
#include "field_draw.h"

void func_00181A08(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    njDrawSprite2D(&copy, n, pri, attr);
}
