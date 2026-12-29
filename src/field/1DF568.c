#include "common.h"

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} Shape;

extern s32 func_001DF588(f32, f32);

s32 func_001DF568(Shape *shape, f32 r) {
    return func_001DF588(shape->unkC, r);
}
