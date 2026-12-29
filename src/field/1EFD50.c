#include "common.h"
#include "field_occ.h"

void *func_0020DD80(s32);
s32 func_002346A8(void *, s32, s32);

void OccFrameAnimBackward(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = func_0020DD80(p->id);

    if (p->wait > 0) {
        p->wait--;
        o->timer = 1;
    } else {
        u32 frame = p->frame;

        if ((u32)p->loop < frame) {
            p->wait = p->delay;
            func_002346A8(model, frame, frame - 1);
            o->timer = 1;
            p->frame--;
        } else {
            o->timer = 0;
        }
    }
}
