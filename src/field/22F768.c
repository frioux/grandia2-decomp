#include "common.h"
#include "field_gph.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

extern Motion *ChrModelGetMotion(Animated *, s16);

/* holds the motion on its last frame */
void ChrObjMotionHoldEndMiniGameDraw(Animated *object) {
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
