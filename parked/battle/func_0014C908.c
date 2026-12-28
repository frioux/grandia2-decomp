/* Parked: score 120. The two loop increments (index and actor) land in swapped registers. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Position;

typedef struct {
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

extern Actor D_00161B18[];
extern Actor D_00162468[];

#define Distance (*(f32 (**)(Position *, Position *))0x1005C4)
#define Atan2 (*(f32 (**)(f32, f32))0x10190C)

void func_0014C908(void) {
    Actor *actor;
    Actor *other;
    f32 best;
    s32 i;
    s32 j;

    for (actor = D_00162468, i = 4; i < 12; actor++, i++) {
        if (actor->state >= 0x40) {
            best = 99999.9f;
            for (j = 0, other = D_00161B18; j < 4; j++, other++) {
                if (other->state >= 0x40 && Distance(&other->position, &actor->position) < best) {
                    best = Distance(&other->position, &actor->position);
                    actor->target = j;
                }
            }
            other = &D_00161B18[actor->target];
            actor->angle = (s32)(Atan2(other->position.x - actor->position.x, other->position.z - actor->position.z) * 65536.0 / 6.283184);
        }
    }
    for (actor = D_00161B18, i = 0; i < 4; actor++, i++) {
        if (actor->state >= 0x40) {
            best = 99999.9f;
            for (j = 4, other = D_00162468; j < 12; j++, other++) {
                if (other->state >= 0x40 && Distance(&actor->position, &other->position) < best) {
                    best = Distance(&actor->position, &other->position);
                    actor->target = j;
                }
            }
            other = &D_00162468[actor->target - 4];
            actor->angle = (s32)(Atan2(other->position.x - actor->position.x, other->position.z - actor->position.z) * 65536.0 / 6.283184);
        }
    }
}
