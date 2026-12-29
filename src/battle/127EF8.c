#include "common.h"
#include "battle.h"
#pragma oldas

extern s32 D_00165730;
extern f32 D_0016D7EC;      /* speed sideways */
extern f32 D_0016D7F0;      /* speed in depth */
extern f32 D_0016D7F4;      /* lead, which also rolls the camera */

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
            D_0016D7EC = D_0016D7F0 = 0.0f;
            D_0016D7F4 = 0.0f;
            shot->step = 1;
        }
        start = (Vec3f *)btlUnits[D_00165730].position;
        camera->x = start->x;
        camera->y = start->y + 100.0f;
        camera->z = start->z;
        camera->offset.x = start->x * 0.7f;
        camera->offset.z = start->z + 800.0f;
        if (camera->duration == 0) {
            shot->step++;
        }
    } else {
        ox = (btlUnits[btlCameraShot.view_unit].position[0] * 0.7f) - camera->offset.x;
        oz = (btlUnits[btlCameraShot.view_unit].position[2] + 800.0f) - camera->offset.z;
        if (__builtin_fabsf(ox) < 100.0f) {
            if (D_0016D7EC > 0.0f) {
                D_0016D7EC -= 0.05f;
                if (D_0016D7EC < 0.0f) {
                    D_0016D7EC = 0.0f;
                }
            } else {
                D_0016D7EC += 0.05f;
                if (D_0016D7EC > 0.0f) {
                    D_0016D7EC = 0.0f;
                }
            }
        } else if (ox > 0.0f) {
            D_0016D7EC += 0.05f;
            if (D_0016D7EC > 2.0f) {
                D_0016D7EC = 2.0f;
            }
        } else {
            D_0016D7EC -= 0.05f;
            if (D_0016D7EC < (-2.0f)) {
                D_0016D7EC = -2.0f;
            }
        }
        if (__builtin_fabsf(oz) < 100.0f) {
            if (D_0016D7F0 > 0.0f) {
                D_0016D7F0 -= 0.05f;
                if (D_0016D7F0 < 0.0f) {
                    D_0016D7F0 = 0.0f;
                }
            } else {
                D_0016D7F0 += 0.05f;
                if (D_0016D7F0 > 0.0f) {
                    D_0016D7F0 = 0.0f;
                }
            }
        } else if (oz > 0.0f) {
            D_0016D7F0 += 0.05f;
            if (D_0016D7F0 > 4.0f) {
                D_0016D7F0 = 4.0f;
            }
        } else {
            D_0016D7F0 -= 0.05f;
            if (D_0016D7F0 < (-4.0f)) {
                D_0016D7F0 = -4.0f;
            }
        }
        camera->offset.x += D_0016D7EC;
        camera->offset.z += D_0016D7F0;
        position = (Vec3f *)btlUnits[btlCameraShot.view_unit].position;
        dx = position->x - camera->x;
        if (__builtin_fabsf(dx) < 50.0f) {
            if (D_0016D7F4 > 0.0f) {
                D_0016D7F4 -= 1.0f;
                if (D_0016D7F4 < 0.0f) {
                    D_0016D7F4 = 0.0f;
                }
            } else {
                D_0016D7F4 += 1.0f;
                if (D_0016D7F4 > 0.0f) {
                    D_0016D7F4 = 0.0f;
                }
            }
        } else if (dx > 0.0f) {
            D_0016D7F4 += 6.0f;
            if (D_0016D7F4 > 150.0f) {
                D_0016D7F4 = 150.0f;
            }
        } else {
            D_0016D7F4 -= 6.0f;
            if (D_0016D7F4 < (-150.0f)) {
                D_0016D7F4 = -150.0f;
            }
        }
        camera->x += (dx + D_0016D7F4) * 0.05f;
        camera->y = position->y + 100.0f;
        camera->z += (position->z - camera->z) * 0.05f;
    }
    camera->roll = (s32)(D_0016D7F4 * 5.0f);
}
