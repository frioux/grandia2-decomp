#include "common.h"

void njSetCameraAngle(u8 *p, s32 value) {
    *(s32 *)(p + 0x1C) = value;
}

typedef struct {
    u8 pad[0x20];
    f32 a, b;
} S;

void njSetCameraDepth(S *s, f32 a, f32 b) {
    s->b = b;
    s->a = a;
    if (s->a < -65535.0f) {
        s->a = -65535.0f;
    } else if (-1.0f < s->a) {
        s->a = -1.0f;
    }
    if (s->b < -65535.0f) {
        s->b = -65535.0f;
    } else if (-1.0f < s->b) {
        s->b = -1.0f;
    }
}
