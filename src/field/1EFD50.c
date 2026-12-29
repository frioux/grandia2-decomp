#include "common.h"
#include "field_occ.h"

void *FldObjGet(s32);
s32 ChrModelSwapTexture(void *, s32, s32);

void OccFrameAnimBackward(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = FldObjGet(p->id);

    if (p->wait > 0) {
        p->wait--;
        o->timer = 1;
    } else {
        u32 frame = p->frame;

        if ((u32)p->loop < frame) {
            p->wait = p->delay;
            ChrModelSwapTexture(model, frame, frame - 1);
            o->timer = 1;
            p->frame--;
        } else {
            o->timer = 0;
        }
    }
}
