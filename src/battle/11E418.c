#include "common.h"
#include "btl_actor.h"

extern void BtlHudComboPopupAdd(s32);
extern void BtlUnitSetState(Actor *, s32);

void BtlUnitStateResume(Actor *p) {
    BtlHudComboPopupAdd(p->index);
    BtlUnitSetState(p, p->queued);
    p->state = p->nextStep;
    p->goal = p->position;
    p->step = 0;
    p->flags &= 0xFFFFFFF7;
}
