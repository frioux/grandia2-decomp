/* Parked: score about 400. The two subtractions before the atan2 load in another order. */
#include "common.h"
#include "battle.h"

typedef struct {
    f32 position[3];
    u8 padC[0x248];
} UnitPosition; /* &D_00161B18[i].position, at the unit's stride */

extern UnitPosition D_00161B98[];
extern f32 *UnitPartPosition(u32, s32);

/* Side on to the actor, from the side away from its target. */
void func_001278F0(BattleCamera *camera, CameraShot *shot) {
    BattleUnit *actor = shot->actor;
    f32 *position = actor->position;
    UnitPosition *other = &D_00161B98[actor->target];
    f32 dz;
    f32 from;
    f32 to;
    s32 angle;

    if (shot->step == 0) {
        camera->roll = 0;
        camera->distance = 240.0f;
        shot->step++;
    }
    camera->x = actor->position[0];
    camera->y = UnitPartPosition(actor->id, 1)[1] + 50.0f;
    camera->z = position[2];
    if (other->position[2] < position[2]) {
        camera->pitch = 0x38E3;
        camera->yaw = (s32)((*(f32 (**)(f32, f32))0x10190C)(other->position[0] - actor->position[0], other->position[2] - position[2]) * 65536.0 / 6.283184);
    } else {
        camera->pitch = 0x471C;
        camera->yaw = (s32)((*(f32 (**)(f32, f32))0x10190C)(actor->position[0] - other->position[0], position[2] - other->position[2]) * 65536.0 / 6.283184);
    }
}
