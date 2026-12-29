#include "common.h"
#include "field_occ.h"

void *FldObjGet(s32);
s32 ChrModelSwapTexture(void *, s32, s32);

void OccTexAnimForward(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = FldObjGet(p->id);

    if (p->wait > 0) {
        p->wait--;
        o->timer = 1;
    } else if ((u32)p->frame < (u32)p->end) {
        p->wait = p->delay;
        ChrModelSwapTexture(model, p->frame, p->frame + 1);
        o->timer = 1;
        p->frame++;
    } else if (p->frame == p->end && !(o->flags & 0x40)) {
        p->wait = p->delay;
        ChrModelSwapTexture(model, p->frame, p->loop);
        o->timer = 1;
        p->frame = p->loop;
    } else {
        o->timer = 0;
    }
}
