#include "common.h"
#include "battle.h"
#include "btl_actor.h"
#pragma oldas

extern s32 btlCameraShotViewUnit;
extern f32 btlCamChaseVelX;      /* speed sideways */
extern f32 btlCamChaseVelZ;      /* speed in depth */
extern f32 btlCamChaseOfsX;      /* lead, which also rolls the camera */

/* Camera shot: follows the unit in view from the side, catching up slowly. */
void BtlCamProcChaseUnit(BattleCamera *camera, CameraShot *shot) {
    Vec3f *position;
    Vec3f *start;
    f32 ox;
    f32 oz;
    f32 dx;

    if (shot->step < 2) {
        if (shot->step == 0) {
            shot->kind |= 0x2000;
            camera->offset.y = 200.0f;
            btlCamChaseVelX = btlCamChaseVelZ = 0.0f;
            btlCamChaseOfsX = 0.0f;
            shot->step = 1;
        }
        start = (Vec3f *)&btlUnits[btlCameraShotViewUnit].position.x;
        camera->x = start->x;
        camera->y = start->y + 100.0f;
        camera->z = start->z;
        camera->offset.x = start->x * 0.7f;
        camera->offset.z = start->z + 800.0f;
        if (camera->duration == 0) {
            shot->step++;
        }
    } else {
        ox = (btlUnits[btlCameraShot.view_unit].position.x * 0.7f) - camera->offset.x;
        oz = (btlUnits[btlCameraShot.view_unit].position.z + 800.0f) - camera->offset.z;
        if (__builtin_fabsf(ox) < 100.0f) {
            if (btlCamChaseVelX > 0.0f) {
                btlCamChaseVelX -= 0.05f;
                if (btlCamChaseVelX < 0.0f) {
                    btlCamChaseVelX = 0.0f;
                }
            } else {
                btlCamChaseVelX += 0.05f;
                if (btlCamChaseVelX > 0.0f) {
                    btlCamChaseVelX = 0.0f;
                }
            }
        } else if (ox > 0.0f) {
            btlCamChaseVelX += 0.05f;
            if (btlCamChaseVelX > 2.0f) {
                btlCamChaseVelX = 2.0f;
            }
        } else {
            btlCamChaseVelX -= 0.05f;
            if (btlCamChaseVelX < (-2.0f)) {
                btlCamChaseVelX = -2.0f;
            }
        }
        if (__builtin_fabsf(oz) < 100.0f) {
            if (btlCamChaseVelZ > 0.0f) {
                btlCamChaseVelZ -= 0.05f;
                if (btlCamChaseVelZ < 0.0f) {
                    btlCamChaseVelZ = 0.0f;
                }
            } else {
                btlCamChaseVelZ += 0.05f;
                if (btlCamChaseVelZ > 0.0f) {
                    btlCamChaseVelZ = 0.0f;
                }
            }
        } else if (oz > 0.0f) {
            btlCamChaseVelZ += 0.05f;
            if (btlCamChaseVelZ > 4.0f) {
                btlCamChaseVelZ = 4.0f;
            }
        } else {
            btlCamChaseVelZ -= 0.05f;
            if (btlCamChaseVelZ < (-4.0f)) {
                btlCamChaseVelZ = -4.0f;
            }
        }
        camera->offset.x += btlCamChaseVelX;
        camera->offset.z += btlCamChaseVelZ;
        position = (Vec3f *)&btlUnits[btlCameraShot.view_unit].position.x;
        dx = position->x - camera->x;
        if (__builtin_fabsf(dx) < 50.0f) {
            if (btlCamChaseOfsX > 0.0f) {
                btlCamChaseOfsX -= 1.0f;
                if (btlCamChaseOfsX < 0.0f) {
                    btlCamChaseOfsX = 0.0f;
                }
            } else {
                btlCamChaseOfsX += 1.0f;
                if (btlCamChaseOfsX > 0.0f) {
                    btlCamChaseOfsX = 0.0f;
                }
            }
        } else if (dx > 0.0f) {
            btlCamChaseOfsX += 6.0f;
            if (btlCamChaseOfsX > 150.0f) {
                btlCamChaseOfsX = 150.0f;
            }
        } else {
            btlCamChaseOfsX -= 6.0f;
            if (btlCamChaseOfsX < (-150.0f)) {
                btlCamChaseOfsX = -150.0f;
            }
        }
        camera->x += (dx + btlCamChaseOfsX) * 0.05f;
        camera->y = position->y + 100.0f;
        camera->z += (position->z - camera->z) * 0.05f;
    }
    camera->roll = (s32)(btlCamChaseOfsX * 5.0f);
}
