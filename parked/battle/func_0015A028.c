/* Parked: score 200 (levers). */
#include "common.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 kind;
    u8 unk4C[0x74];
    s32 side;
    s32 unkC4;
    f32 position;
    u8 unkCC[0x188];
} Actor;

extern Actor D_00161B18[];

typedef struct {
    f32 value[2];
} Best;

typedef struct {
    s32 unk0;
    s32 first;
    s32 second;
} Pick;

void func_0015A028(Pick *pick, s16 from, s32 to) {
    f32 best[2];
    Actor *actor;
    f32 position;
    s32 i;
    best[0] = (best[1] = 999999.875f);
    actor = &D_00161B18[from];
    for (i = from; i < to; i++, actor++) {
        if (actor->kind >= 0x40) {
            position = actor->position;
            if (actor->side != 2) {
                position += 1.0f;
            }
            if (position < best[0]) {
                best[1] = best[0];
                best[0] = position;
                pick->second = pick->first;
                pick->first = i;
            } else
                if (position < best[1]) {
                pick->second = i;
                best[1] = position;
            }
        }
    }
}
