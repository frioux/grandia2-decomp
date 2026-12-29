#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern s32 gSpecialBattle;
extern void BtlCamCalcUnitsCentre(f32 *x, f32 *z, s32 weighted);

/* The distance from (x, z) to the farthest unit on the field, and which. */
f32 BtlCamFarthestUnitDist(s32 *index, f32 x, f32 z) {
    f32 best = 0.0f;
    s32 i;
    s32 found;
    Actor *e = btlUnits;

    for (i = 0; i < 0xC; i++, e++) {
        if (e->life >= 0x40) {
            f32 dx = e->position.x - x;
            f32 dz = e->position.z - z;
            f32 d = njSqrt(dx * dx + dz * dz);

            if (best < d) {
                best = d;
                found = i;
            }
        }
    }
    if (index != NULL) {
        *index = found;
    }
    return best;
}

/* The first of the views a player can choose: follows the middle of the
 * fight, weighted to who is acting, a quarter of the way at a time. */
void BtlCamProcOverview(BattleCamera *camera, CameraShot *shot) {
    f32 x;
    f32 z;
    f32 far;
    s32 angle;

    if (shot->step == 0) {
        camera->smooth_yaw = 0;
        camera->smooth_pitch = 0;
        camera->smooth_offset.x = camera->smooth_offset.z = camera->smooth_distance = 0.0f;
        shot->step++;
        shot->timer = 0;
    }
    BtlCamCalcUnitsCentre(&x, &z, 0);
    far = BtlCamFarthestUnitDist(NULL, x, z);
    camera->smooth_distance = (camera->smooth_distance + (far + 192.0f - shot->distance - camera->smooth_distance) * 0.05f) * 0.25f;
    BtlCamCalcUnitsCentre(&x, &z, 1);
    if (gSpecialBattle != 4 && (u32)(gSpecialBattle - 1) < 9) {
        angle = 0x3F00 - (s32)(z / 150.0f * 512.0f);
        if (angle < 0x3D00) {
            angle = 0x3D00;
        } else if (angle > 0x4100) {
            angle = 0x4100;
        }
        if (gSpecialBattle == 8) {
            angle += 0x200;
        }
    } else {
        angle = 0x2E00 - (s32)(z / 150.0f * 2048.0f);
        if (angle < 0x2600) {
            angle = 0x2600;
        } else if (angle > 0x3600) {
            angle = 0x3600;
        }
    }
    angle -= (u16)shot->pitch;
    camera->smooth_pitch = (camera->smooth_pitch + (s32)((f32)(angle - camera->smooth_pitch) * 0.05f)) / 4;
    angle = 0x8000 - (s32)(x / 150.0f * 4096.0f);
    if (angle < 0x7000) {
        angle = 0x7000;
    } else if (angle > 0x9000) {
        angle = 0x9000;
    }
    x = x - shot->target.x;
    z = z - shot->target.z;
    angle -= (u16)shot->yaw;
    camera->smooth_yaw = (camera->smooth_yaw + (s32)((f32)(angle - camera->smooth_yaw) * 0.05f)) / 4;
    camera->smooth_offset.x = (camera->smooth_offset.x + (x - camera->smooth_offset.x) * 0.05f) * 0.25f;
    camera->smooth_offset.z = (camera->smooth_offset.z + (z - camera->smooth_offset.z) * 0.05f) * 0.25f;
    camera->x = shot->target.x + camera->smooth_offset.x;
    camera->pitch = shot->pitch + camera->smooth_pitch;
    camera->z = shot->target.z + camera->smooth_offset.z;
    camera->yaw = shot->yaw + camera->smooth_yaw;
    camera->roll = 0;
    camera->distance = shot->distance + camera->smooth_distance;
    if (gSpecialBattle != 4 && (u32)(gSpecialBattle - 1) < 9) {
        if (gSpecialBattle == 8) {
            camera->y = 250.0f;
        } else {
            camera->y = 200.0f;
        }
    } else {
        camera->y = 100.0f;
    }
}

/* One view of the whole fight, from a little to one side. */
void BtlCamProcOverviewInit(BattleCamera *camera, CameraShot *shot) {
    f32 x;
    f32 z;
    f32 far;
    s32 angle;

    if (shot->step == 0) {
        shot->step = 1;
        BtlCamCalcUnitsCentre(&x, &z, 0);
        far = BtlCamFarthestUnitDist(NULL, x, z);
        camera->distance = far + 320.0f;
        angle = 0x2E00 - (s32)(z / 150.0f * 2048.0f);
        if (angle < 0x2600) {
            angle = 0x2600;
        } else if (angle > 0x3600) {
            angle = 0x3600;
        }
        camera->pitch = angle;
        angle = 0x8000 - (s32)(x / 150.0f * 4096.0f);
        if (angle < 0x7000) {
            angle = 0x7000;
        } else if (angle > 0x9000) {
            angle = 0x9000;
        }
        camera->z = z;
        camera->yaw = angle;
        camera->x = x;
        camera->y = 100.0f;
        camera->roll = 0;
    }
}
