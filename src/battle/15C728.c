#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern s32 AiTryHeal(Actor *, s32, f32);
extern s32 AiTryDefend(void *object);
extern void AiCriticalNearestToAct(void *object);

void AiTacticBasic(Actor *object) {
    if (AiTryHeal(object, 0, 0.3f) == 0 && AiTryDefend(object) == 0) {
        if (syRand() * (1.0f / 32768) < 0.2f) {
            AiCriticalNearestToAct(object);
        } else {
            object->target = AiPickTarget(object, 0, 4);
            BtlUnitSetState(object, 0x85);
        }
    }
}
