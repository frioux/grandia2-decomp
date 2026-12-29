#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

/* The view's horizontal half-angle as a ratio to the 4:3 screen's. */
f32 BtlCamFovScale(void) {
    f32 c = njSin((s32)(btlCameraShot.fov * 0.5f));
    f32 s = njCos((s32)(btlCameraShot.fov * 0.5f));

    return s / c * 0.57735026f;
}

extern void BtlCamProcOverview(BattleCamera *, CameraShot *);
extern void BtlCamProcFixed(BattleCamera *, CameraShot *);
extern void BtlCamProcChaseUnit(BattleCamera *, CameraShot *);
extern void BtlCamProcBehindUnit(BattleCamera *, CameraShot *);
extern void BtlCamProcWatchActor(BattleCamera *, CameraShot *);
extern void BtlCamProcActorAndTarget(BattleCamera *, CameraShot *);
extern void BtlCamProcSideOn(BattleCamera *, CameraShot *);
extern void BtlCamProcUnitPair(BattleCamera *, CameraShot *);
extern void BtlCamProcOverviewInit(BattleCamera *, CameraShot *);
extern void BtlCamProcTargets(BattleCamera *, CameraShot *);

/* Starts camera shot `kind`, moving there from the current view over `time`
 * frames; with `shot` given, `kind` 0 keeps it. */
void CameraStart(s32 kind, s32 time, Actor *actor, void (*shot)(BattleCamera *, CameraShot *)) {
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
            camera->shot = BtlCamProcFixed;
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
        camera->shot = BtlCamProcWatchActor;
        break;
    case 3:
        camera->shot = BtlCamProcActorAndTarget;
        break;
    case 4:
        camera->shot = BtlCamProcSideOn;
        break;
    case 5:
        camera->shot = BtlCamProcUnitPair;
        break;
    case 6:
        camera->shot = BtlCamProcFixed;
        break;
    case 7:
        camera->shot = BtlCamProcOverviewInit;
        break;
    case 8:
        camera->shot = BtlCamProcTargets;
        break;
    }
}
