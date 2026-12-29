#include "common.h"
#include "btl_actor.h"

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Object;

extern Actor btlEnemyUnits[];
extern void BtlUnitSetState(void *object, s32 command);

void AiCriticalNearestToAct(Object *object) {
    Actor *actors = btlEnemyUnits;
    s32 i;
    f32 best = 9999.9f;
    f32 position;

    for (i = 4; i < 12; i++) {
        if (actors[i - 4].life >= 0x40) {
            position = actors[i - 4].charge;
            if (actors[i - 4].unkC0 == 2) {
                position = 1.0f - position;
            }
            if (position < best) {
                object->target = i;
                best = position;
            }
        }
    }
    BtlUnitSetState(object, 0x86);
}
