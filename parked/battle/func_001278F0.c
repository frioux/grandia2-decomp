#include "common.h"

typedef struct {
    u32 unit;
    u8 pad4[0x54];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
} Actor1278F0;

typedef struct {
    f32 position[3];
    u8 padC[0x248];
} Member1278F0;

typedef struct {
    u8 pad0[8];
    s32 step;
    Actor1278F0 *actor;
} Shot1278F0;

typedef struct {
    u8 pad0[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 pad40[0xC];
    s32 pitch;
    s32 yaw;
    s32 unk54;
    f32 distance;
} Camera1278F0;

extern Member1278F0 D_00161B98[];
extern f32 *func_001185B8(u32, s32);

void func_001278F0(Camera1278F0 *camera, Shot1278F0 *shot) {
    Actor1278F0 *actor = shot->actor;
    f32 *position = actor->position;
    Member1278F0 *other = &D_00161B98[actor->target];
    f32 from;
    f32 to;
    f32 dz;
    f32 dx;
    s32 pitch;

    if (shot->step == 0) {
        camera->unk54 = 0;
        camera->distance = 240.0f;
        shot->step++;
    }
    camera->x = actor->position[0];
    camera->y = func_001185B8(actor->unit, 1)[1] + 50.0f;
    camera->z = position[2];
//{
    if (other->position[2] < position[2]) {
//P
        pitch = 0x38E3;
        to = other->position[0];
        from = actor->position[0];
        dz = other->position[2] - position[2];
//E
    } else {
//P
        pitch = 0x471C;
        to = actor->position[0];
        from = other->position[0];
        dz = position[2] - other->position[2];
//E
    }
    camera->pitch = pitch;
    camera->yaw = (s32)((*(f32 (**)(f32, f32))0x10190C)(to - from, dz) * 65536.0 / 6.283184);
//|
    if (other->position[2] < position[2]) {
        pitch = 0x38E3;
        dx = other->position[0] - actor->position[0];
        dz = other->position[2] - position[2];
    } else {
        pitch = 0x471C;
        dx = actor->position[0] - other->position[0];
        dz = position[2] - other->position[2];
    }
    camera->pitch = pitch;
    camera->yaw = (s32)((*(f32 (**)(f32, f32))0x10190C)(dx, dz) * 65536.0 / 6.283184);
//}
}
