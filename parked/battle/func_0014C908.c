/* Parked: score 85 (permuter). */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Position;
typedef struct  {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0xC];
    s32 target;
    u8 unk5C[0x24];
    Position position;
    u8 unk8C[0x1C];
    s32 angle;
    u8 unkAC[0x1A8];
} Actor;
extern Actor btlUnits[];
extern Actor btlEnemyUnits[];

void func_0014C908(void) {
    Actor *new_var;
    Actor *actor;
    Actor *other;
    f32 best;
    s32 i;
    s32 j;
    for (actor = btlEnemyUnits, i = 4; i < 12; actor++, i++) {
        if (actor->state >= 0x40) {
            best = 99999.9f;
            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if ((other->state >= 0x40) && ((*((f32 (**)(Position *, Position *)) njDistanceP2PSlot))(&other->position, &actor->position) < best)) {
                    best = (*((f32 (**)(Position *, Position *)) njDistanceP2PSlot))(&other->position, &actor->position);
                    actor->target = j;
                }
            }
            other = &btlUnits[actor->target];
            actor->angle = (s32) ((atan2f(other->position.x - actor->position.x, other->position.z - actor->position.z) * 65536.0) / 6.283184);
        }
    }
    for (actor = btlUnits, i = 0; i < 4; actor++, i++) {
        do {
            if (actor->state >= 0x40) {
                best = 99999.9f;
                new_var = (other = btlEnemyUnits);
                for (j = 4, new_var; j < 12; j++, other++) {
                    if ((other->state >= 0x40) && ((*((f32 (**)(Position *, Position *)) njDistanceP2PSlot))(&actor->position, &other->position) < best)) {
                        best = (*((f32 (**)(Position *, Position *)) njDistanceP2PSlot))(&actor->position, &other->position);
                        actor->target = j;
                    }
                }
                other = &btlEnemyUnits[actor->target - 4];
                actor->angle = (s32) ((atan2f(other->position.x - actor->position.x, other->position.z - actor->position.z) * 65536.0) / 6.283184);
            }
        }
        while (0);
    }
}
