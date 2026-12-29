#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

/* Watches the actor from 640 away for 0x40 frames. */
void BtlCamProcWatchActor(BattleCamera *camera, CameraShot *shot) {
    f32 *position = &shot->actor->position.x;

    if (shot->step == 0) {
        camera->roll = 0;
        camera->x = shot->actor->position.x;
        camera->y = 100.0f;
        shot->timer = 0x40;
        camera->z = position[2];
        shot->step++;
    }
    if (shot->timer > 0) {
        shot->timer--;
    }
    camera->distance = 640.0f;
}

/* Frames the actor and the unit it aims at. */
typedef struct {
    f32 position[3];
    u8 padC[0x248];
} UnitPosition; /* &btlUnits[i].position, at the unit's stride */

extern UnitPosition btlUnitPositions[];
extern f32 *UnitPartPosition(u32, s32);

void BtlCamProcActorAndTarget(BattleCamera *camera, CameraShot *shot) {
    Actor *actor;
    UnitPosition *other;
    f32 *position;
    f32 *a;
    f32 distance;
    f32 ratio;
    f32 scale;
    f32 height;

    if (shot->step == 0) {
        actor = shot->actor;
        position = &actor->position.x;
        other = &btlUnitPositions[actor->target];
        distance = njDistanceP2P(position, other);
        ratio = distance / 320.0f;
        camera->distance = distance * 0.5f + 640.0f;
        scale = ratio + 1.0f;
        camera->x = (other->position[0] * ratio + actor->position.x) / scale;
        camera->z = (other->position[2] * ratio + position[2]) / scale;
        a = UnitPartPosition(shot->actor->index, 1);
        height = UnitPartPosition(shot->actor->target, 1)[1];
        camera->roll = 0;
        shot->step++;
        camera->y = (a[1] + height) * 0.5f + 50.0f;
    }
}

/* Side on to the actor, from the side away from its target. */
void BtlCamProcSideOn(BattleCamera *camera, CameraShot *shot) {
    Actor *actor = shot->actor;
    f32 *position = &actor->position.x;
    UnitPosition *other = &btlUnitPositions[actor->target];
    f32 dz;
    f32 from;
    f32 to;
    s32 angle;

    if (shot->step == 0) {
        camera->roll = 0;
        camera->distance = 240.0f;
        shot->step++;
    }
    camera->x = actor->position.x;
    camera->y = UnitPartPosition(actor->index, 1)[1] + 50.0f;
    camera->z = position[2];
    if (other->position[2] < position[2]) {
        camera->pitch = 0x38E3;
        camera->yaw = (s32)(((f32 (*)(f32, f32)) *(s32 *)atan2fSlot)(other->position[0] - actor->position.x, other->position[2] - position[2]) * 65536.0 / 6.283184);
    } else {
        camera->pitch = 0x471C;
        camera->yaw = (s32)(((f32 (*)(f32, f32)) *(s32 *)atan2fSlot)(actor->position.x - other->position[0], position[2] - other->position[2]) * 65536.0 / 6.283184);
    }
}
