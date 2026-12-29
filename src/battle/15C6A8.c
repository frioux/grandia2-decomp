#include "common.h"
#include "btl_actor.h"

extern s32 AiPickTarget(void *object, s32 a, s32 b);
extern void BtlUnitSetState(void *object, s32 command);

s32 AiTryDefend(Actor *object) {
    if ((f32)object->health / (f32)object->maxHealth <= 0.1f) {
        object->target = AiPickTarget(object, 0, 4);
        BtlUnitSetState(object, 0x84);
        return 1;
    }
    return 0;
}
