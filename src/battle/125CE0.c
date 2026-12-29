#include "common.h"
#include "battle.h"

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

extern Follow00125DE0 D_00165778;
extern void func_00125DE0(BattleCamera *, CameraShot *);

void func_00125CE0(void *model, Clip00125DE0 *clip, s32 time) {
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
    camera->shot = func_00125DE0;
    D_00165778.model = model;
    D_00165778.clip = clip;
    D_00165778.speed = 0.5f;
    D_00165778.frame = 0.0f;
    D_00165778.offset.x = 0.0f;
    D_00165778.offset.y = 0.0f;
    D_00165778.offset.z = 0.0f;
    D_00165778.height = 0.0f;
    D_00165778.distance = 0.0f;
    D_00165778.pitch = 0;
    D_00165778.yaw = 0;
    D_00165778.roll = 0;
    D_00165778.mode = 0;
}
