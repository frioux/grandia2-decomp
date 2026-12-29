#include "common.h"
#include "field_gph.h"

void ChrObjSetMotionNumberMapLoad(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ChrObjGetMotionFrameMapLoad(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ChrObjSetMotionFrameMapLoad(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

extern Motion *ChrModelGetMotion(Animated *, s16);

/* holds the motion on its last frame */
void ChrObjMotionHoldEndMapLoad(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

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

f32 ChrObjMotionLastFrameVecMapLoad(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}
