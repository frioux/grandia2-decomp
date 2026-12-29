/* score 20. Two stores (midFrame and next) come in the other order. */
#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccAnim {
    s16 id;
    u8 pad2[2];
    s32 first;
    s32 mid;
    s32 last;
    s32 next;
    s32 midFrame;
    s32 lastFrame;
    s16 state;
} OccAnim;

void *FldObjGet(s32);
void OccEnd(OccEntry *);
void ChrModelSwapTexture(void *, s32, s32, s32);

void OccFrameAnimForwardStart(OccEntry *o) {
    OccAnim *s = (OccAnim *)((u8 *)(o) + 0x20);
    void *m = FldObjGet(((OccAnim *)((u8 *)(o) + 0x20))->id);
    s32 first;
    s32 next;
    s32 mid;
    s32 last;

    if (m == 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
    s->state = 0;
    s->midFrame = s->first + s->mid;
    s->lastFrame = s->first + s->last + 1;
    ChrModelSwapTexture(m, s->first, s->lastFrame, s->next = s->first + 1);
}
