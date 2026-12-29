#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 fxAfterimageSnap;

void BtlSparksInit(void) {
    s32 i;
    SparkSlot *p = btlSparks;

    for (i = 0xF; i >= 0; i--) {
        p->data = 0;
        p++;
    }
    fxAfterimageSnap = 0;
}
