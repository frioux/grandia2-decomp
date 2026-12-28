#include "common.h"
#include "battle.h"
#include "slots.h"

/* The view's horizontal half-angle as a ratio to the 4:3 screen's. */
f32 func_00125A78(void) {
    f32 c = njSin((s32)(btlCameraShot.fov * 0.5f));
    f32 s = njCos((s32)(btlCameraShot.fov * 0.5f));

    return s / c * 0.57735026f;
}

extern void BtlCamProcOverview(BattleCamera *, CameraShot *);
extern void func_00127A20(BattleCamera *, CameraShot *);
extern void BtlCamProcChaseUnit(BattleCamera *, CameraShot *);
extern void BtlCamProcBehindUnit(BattleCamera *, CameraShot *);
extern void func_00127730(BattleCamera *, CameraShot *);
extern void func_00127798(BattleCamera *, CameraShot *);
extern void func_001278F0(BattleCamera *, CameraShot *);
extern void func_00127A58(BattleCamera *, CameraShot *);
extern void BtlCamProcOverviewInit(BattleCamera *, CameraShot *);
extern void BtlCamProcTargets(BattleCamera *, CameraShot *);

/* Starts camera shot `kind`, moving there from the current view over `time`
 * frames; with `shot` given, `kind` 0 keeps it. */
void CameraStart(s32 kind, s32 time, BattleUnit *actor, void (*shot)(BattleCamera *, CameraShot *)) {
    BattleCamera *camera = &btlCamera;
    s32 pitch, yaw, roll;
    f32 distance;

    btlCameraShot.kind = kind;
    btlCameraShot.step = 0;
    camera->time = time;
    btlCameraShot.actor = actor;
    camera->duration = time;
    camera->from = btlCameraShot.target;
    *(Vec3f *)&camera->x = camera->from;
    pitch = (u16)btlCameraShot.pitch;
    yaw = (u16)btlCameraShot.yaw;
    roll = (u16)btlCameraShot.roll;
    distance = btlCameraShot.distance;
    camera->from_offset = btlCameraShot.offset;
    camera->offset = camera->from_offset;
    camera->from_pitch = pitch;
    camera->from_yaw = yaw;
    camera->from_roll = roll;
    camera->from_distance = distance;
    camera->pitch = pitch;
    camera->yaw = yaw;
    camera->roll = roll;
    camera->distance = distance;
    switch (kind) {
    case 0:
        camera->shot = shot;
        break;
    case 1:
        switch (btlCameraShot.view) {
        case 1:
            camera->shot = func_00127A20;
            break;
        case 2:
            camera->shot = BtlCamProcChaseUnit;
            break;
        case 3:
            camera->shot = BtlCamProcBehindUnit;
            break;
        default:
            camera->shot = BtlCamProcOverview;
            break;
        }
        break;
    case 2:
        camera->shot = func_00127730;
        break;
    case 3:
        camera->shot = func_00127798;
        break;
    case 4:
        camera->shot = func_001278F0;
        break;
    case 5:
        camera->shot = func_00127A58;
        break;
    case 6:
        camera->shot = func_00127A20;
        break;
    case 7:
        camera->shot = BtlCamProcOverviewInit;
        break;
    case 8:
        camera->shot = BtlCamProcTargets;
        break;
    }
}
