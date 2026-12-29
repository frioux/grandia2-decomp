#include "common.h"

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} Shape;

extern s32 MapCollPushCircle(f32, f32);

s32 MapBorderSlideCircle(Shape *shape, f32 r) {
    return MapCollPushCircle(shape->unkC, r);
}
