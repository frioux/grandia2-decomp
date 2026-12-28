/* Parked: score 85 (permuter). */
#include "common.h"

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
extern Actor D_00161B18[];
extern Actor D_00162468[];

void func_0014C908(void) {
//P
    Actor *new_var;
    Actor *actor;
    Actor *other;
    f32 best;
    s32 i;
    s32 j;
//E
    for (actor = D_00162468, i = 4; i < 12; actor++, i++) {
        if (actor->state >= 0x40) {
            best = 99999.9f;
            for (j = 0, other = D_00161B18; j < 4; j++, other++) {
                if ((other->state >= 0x40) && ((*((f32 (**)(Position *, Position *)) 0x1005C4))(&other->position, &actor->position) < best)) {
                    best = (*((f32 (**)(Position *, Position *)) 0x1005C4))(&other->position, &actor->position);
                    actor->target = j;
                }
            }
            other = &D_00161B18[actor->target];
            actor->angle = (s32) (((*((f32 (**)(f32, f32)) 0x10190C))(other->position.x - actor->position.x, other->position.z - actor->position.z) * 65536.0) / 6.283184);
        }
    }
    for (actor = D_00161B18, i = 0; i < 4; actor++, i++) {
        do {
            if (actor->state >= 0x40) {
                best = 99999.9f;
                new_var = (other = D_00162468);
                for (j = 4, new_var; j < 12; j++, other++) {
                    if ((other->state >= 0x40) && ((*((f32 (**)(Position *, Position *)) 0x1005C4))(&actor->position, &other->position) < best)) {
                        best = (*((f32 (**)(Position *, Position *)) 0x1005C4))(&actor->position, &other->position);
                        actor->target = j;
                    }
                }
                other = &D_00162468[actor->target - 4];
                actor->angle = (s32) (((*((f32 (**)(f32, f32)) 0x10190C))(other->position.x - actor->position.x, other->position.z - actor->position.z) * 65536.0) / 6.283184);
            }
        }
        while (0);
    }
}
