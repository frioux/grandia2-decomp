#include "common.h"
#include "field_gph.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

extern Motion *ChrModelGetMotion(Animated *, s16);

/* holds the motion on its last frame */

f32 ChrObjMotionLastFrameVecParty(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}
