#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern s32 AiPickTarget(void *object, s32 a, s32 b);
extern void BtlUnitSetState(void *object, s32 command);
extern s32 AiTryHeal(void *object, s32 a, f32 b);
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
