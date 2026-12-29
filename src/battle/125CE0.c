#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    s32 unk0;
    s32 frames;                 /* +0x4 */
} Clip00125DE0;

typedef struct {
    void *model;                /* +0x0 */
    Clip00125DE0 *clip;         /* +0x4 */
    f32 speed;                  /* +0x8 */
    f32 frame;                  /* +0xC */
    Vec3f offset;               /* +0x10 */
    f32 height;                 /* +0x1C */
    f32 distance;               /* +0x20 */
    s32 pitch;                  /* +0x24 */
    s32 yaw;                    /* +0x28 */
    s32 roll;                   /* +0x2C */
    s32 mode;                   /* +0x30 */
} Follow00125DE0;

extern Follow00125DE0 btlCamMotion;
extern void BtlCamProcMotion(BattleCamera *, CameraShot *);

void BtlCamMotionStart(void *model, Clip00125DE0 *clip, s32 time) {
    BattleCamera *camera = &btlCamera;

    camera->time = time;
    btlCameraShot.kind = 0;
    camera->duration = time;
    camera->from = btlCameraShot.target;
    *(Vec3f *)&camera->x = camera->from;
    camera->from_offset = btlCameraShot.offset;
    camera->offset = camera->from_offset;
    camera->pitch = camera->from_pitch = (u16)btlCameraShot.pitch;
    camera->yaw = camera->from_yaw = (u16)btlCameraShot.yaw;
    camera->roll = camera->from_roll = (u16)btlCameraShot.roll;
    camera->distance = camera->from_distance = btlCameraShot.distance;
    camera->shot = BtlCamProcMotion;
    btlCamMotion.model = model;
    btlCamMotion.clip = clip;
    btlCamMotion.speed = 0.5f;
    btlCamMotion.frame = 0.0f;
    btlCamMotion.offset.x = 0.0f;
    btlCamMotion.offset.y = 0.0f;
    btlCamMotion.offset.z = 0.0f;
    btlCamMotion.height = 0.0f;
    btlCamMotion.distance = 0.0f;
    btlCamMotion.pitch = 0;
    btlCamMotion.yaw = 0;
    btlCamMotion.roll = 0;
    btlCamMotion.mode = 0;
}
