#include "common.h"

void func_001FEDA0(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 func_001FEDA8(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void func_001FEDB0(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
} Animated;

extern Motion *func_00216FB0(Animated *, s16);

/* holds the motion on its last frame */
void func_001FEDB8(Animated *object) {
    Motion *motion = func_00216FB0(object, object->motion);

    if (motion != NULL) {
        if (object->flags & 0x800) {
            if (object->frame + 2.0f >= motion->frames) {
                object->frame = motion->frames - 2.0f;
            }
        } else {
            if (object->frame + 1.0f >= motion->frames) {
                object->frame = motion->frames - 1.0f;
            }
        }
    }
}

f32 func_001FEF18(Animated *object) {
    Motion *motion = func_00216FB0(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}
