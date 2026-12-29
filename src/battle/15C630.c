#include "common.h"

typedef struct {
    u8 unk0[0x48];
    s32 kind;
    u8 unk4C[0x74];
    s32 side;
    s32 unkC4;
    f32 position;
    u8 unkCC[0x188];
} Unk162468;

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Object;

extern Unk162468 btlEnemyUnits[];
extern void BtlUnitSetState(void *object, s32 command);

void AiCriticalNearestToAct(Object *object) {
    Unk162468 *actors = btlEnemyUnits;
    s32 i;
    f32 best = 9999.9f;
    f32 position;

    for (i = 4; i < 12; i++) {
        if (actors[i - 4].kind >= 0x40) {
            position = actors[i - 4].position;
            if (actors[i - 4].side == 2) {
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
