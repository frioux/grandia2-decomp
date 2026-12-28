/* Parked: score 445. Same code, two registers differ (from_yaw in a3, not a2). */
#include "common.h"
#include "battle.h"
#include "slots.h"

/* Moves the view a step along the camera move in progress. */
void BtlCamBlend(void) {
    f32 t;
    f32 eased;
    f32 turn;
    s32 delta;


    if (btlCamera.duration == 0) {
        btlCameraShot.target = *(Vec3f *)&btlCamera.x;
        btlCameraShot.offset = btlCamera.offset;
        *(Vec3f *)&btlCameraShot.pitch = *(Vec3f *)&btlCamera.pitch;
        btlCameraShot.distance = btlCamera.distance;
        return;
    }
    t = 1.0f - (*(f32 (**)(f32, f32))powfSlot)((f32)btlCamera.time / (f32)btlCamera.duration, 3.0f);
    eased = (njCos((s32)((f32)btlCamera.time / (f32)btlCamera.duration * 32768.0f)) + 1.0f) * 0.5f;
    btlCameraShot.distance = btlCamera.from_distance + (btlCamera.distance - btlCamera.from_distance) * t;
    btlCameraShot.target.x = btlCamera.from.x + (btlCamera.x - btlCamera.from.x) * t;
    btlCameraShot.target.y = btlCamera.from.y + (btlCamera.y - btlCamera.from.y) * t;
    btlCameraShot.target.z = btlCamera.from.z + (btlCamera.z - btlCamera.from.z) * t;
    btlCameraShot.offset.x = btlCamera.from_offset.x + (btlCamera.offset.x - btlCamera.from_offset.x) * t;
    btlCameraShot.offset.y = btlCamera.from_offset.y + (btlCamera.offset.y - btlCamera.from_offset.y) * t;
    btlCameraShot.offset.z = btlCamera.from_offset.z + (btlCamera.offset.z - btlCamera.from_offset.z) * t;
    btlCameraShot.pitch = (s32)((f32)btlCamera.from_pitch + (f32)(btlCamera.pitch - btlCamera.from_pitch) * eased);
    delta = (btlCamera.yaw - btlCamera.from_yaw) & 0xFFFF;
    if (delta < 0x8000) {
        btlCameraShot.yaw = (s32)((f32)btlCamera.from_yaw + (f32)delta * eased);
    } else {
        btlCameraShot.yaw = (s32)((f32)btlCamera.from_yaw - (f32)(0x10000 - delta) * eased);
    }
    delta = (btlCamera.roll - btlCamera.from_roll) & 0xFFFF;
    if (delta < 0x8000) {
        btlCameraShot.roll = (s32)((f32)btlCamera.from_roll + (f32)delta * t);
    } else {
        btlCameraShot.roll = (s32)((f32)btlCamera.from_roll - (f32)(0x10000 - delta) * t);
    }
    if (--btlCamera.time <= 0) {
        btlCamera.duration = 0;
    }
}
