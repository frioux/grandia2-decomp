#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x58];
    s32 target;
    u8 unk5C[0xD4];
    s32 unk130;
    s32 unk134;
} Object;

extern s32 AiPickTarget(void *object, s32 a, s32 b);
extern void BtlUnitSetState(void *object, s32 command);
extern s32 AiTryHeal(void *object, s32 a, f32 b);
extern s32 AiTryDefend(void *object);
extern void AiCriticalNearestToAct(void *object);

void AiTacticBasic(Object *object) {
    if (AiTryHeal(object, 0, 0.3f) == 0 && AiTryDefend(object) == 0) {
        if (syRand() * (1.0f / 32768) < 0.2f) {
            AiCriticalNearestToAct(object);
        } else {
            object->target = AiPickTarget(object, 0, 4);
            BtlUnitSetState(object, 0x85);
        }
    }
}
