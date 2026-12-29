#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

/* Moves the view a step along the camera move in progress. */
void BtlCamBlend(void) {
    f32 t;
    f32 eased;
    s32 yaw;
    s32 roll;
    BattleCamera *camera = &btlCamera;

    if (camera->duration == 0) {
        btlCameraShot.target = *(Vec3f *)&camera->x;
        btlCameraShot.offset = camera->offset;
        *(Vec3f *)&btlCameraShot.pitch = *(Vec3f *)&camera->pitch;
        btlCameraShot.distance = camera->distance;
        return;
    }
    t = 1.0f - (*(f32 (**)(f32, f32))powfSlot)((f32)camera->time / (f32)camera->duration, 3.0f);
    eased = (njCos((s32)((f32)camera->time / (f32)camera->duration * 32768.0f)) + 1.0f) * 0.5f;
    btlCameraShot.distance = camera->from_distance + (camera->distance - camera->from_distance) * t;
    btlCameraShot.target.x = camera->from.x + (camera->x - camera->from.x) * t;
    btlCameraShot.target.y = camera->from.y + (camera->y - camera->from.y) * t;
    btlCameraShot.target.z = camera->from.z + (camera->z - camera->from.z) * t;
    btlCameraShot.offset.x = camera->from_offset.x + (camera->offset.x - camera->from_offset.x) * t;
    btlCameraShot.offset.y = camera->from_offset.y + (camera->offset.y - camera->from_offset.y) * t;
    btlCameraShot.offset.z = camera->from_offset.z + (camera->offset.z - camera->from_offset.z) * t;
    btlCameraShot.pitch = (s32)((f32)camera->from_pitch + (f32)(camera->pitch - camera->from_pitch) * eased);
    yaw = (camera->yaw - camera->from_yaw) & 0xFFFF;
    if (yaw < 0x8000) {
        btlCameraShot.yaw = (s32)((f32)camera->from_yaw + (f32)yaw * eased);
    } else {
        btlCameraShot.yaw = (s32)((f32)camera->from_yaw - (f32)(0x10000 - yaw) * eased);
    }
    roll = (camera->roll - camera->from_roll) & 0xFFFF;
    if (roll < 0x8000) {
        btlCameraShot.roll = (s32)((f32)camera->from_roll + (f32)roll * t);
    } else {
        btlCameraShot.roll = (s32)((f32)camera->from_roll - (f32)(0x10000 - roll) * t);
    }
    if (--camera->time <= 0) {
        camera->duration = 0;
    }
}
