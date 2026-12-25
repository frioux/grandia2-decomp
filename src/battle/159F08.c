#include "common.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 kind;
    u8 unk4C[0x34];
    f32 x;
    s32 unk84;
    f32 z;
    u8 unk8C[0x1C8];
} Actor;

typedef struct {
    Actor *self;
    s32 first;
    s32 second;
} Pick;

extern Actor D_00161B18[];

void func_00159F08(Pick *pick, s32 from, s32 to) {
    f32 best[2];
    Actor *actor;
    f32 distance;
    f32 dx;
    f32 dz;
    s32 i;

    best[0] = best[1] = 999999.875f;
    i = from;
    actor = &D_00161B18[i];
    for (i = from; i < to; i++, actor++) {
        if (actor->kind >= 0x40 && actor->index != pick->self->index) {
            dx = pick->self->x - actor->x;
            dz = pick->self->z - actor->z;
            distance = (*(f32 (**)(f32))0x100A4C)(dx * dx + dz * dz);
            if (distance < best[0]) {
                best[1] = best[0];
                best[0] = distance;
                pick->second = pick->first;
                pick->first = i;
            } else if (distance < best[1]) {
                best[1] = distance;
                pick->second = i;
            }
        }
    }
}
