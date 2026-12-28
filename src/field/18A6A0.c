#include "common.h"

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

f32 ObjMotionLastFrameC(Animated *object) {
    Motion *motion = func_00216FB0(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}
