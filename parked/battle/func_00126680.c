/* Parked: score 445. Same code, two registers differ (from_yaw in a3, not a2). */
#include "common.h"
#include "battle.h"

/* Moves the view a step along the camera move in progress. */
void func_00126680(void) {
    f32 t;
    f32 eased;
    f32 turn;
    s32 delta;
//{

//|
    BattleCamera *camera = &D_16D768;
//}

    if (D_16D768.duration == 0) {
        D_001656E8.target = *(Vec3f *)&D_16D768.x;
        D_001656E8.offset = D_16D768.offset;
        *(Vec3f *)&D_001656E8.pitch = *(Vec3f *)&D_16D768.pitch;
        D_001656E8.distance = D_16D768.distance;
        return;
    }
    t = 1.0f - ((f32 (*)(f32, f32)) *(s32 *)0x101968)((f32)D_16D768.time / (f32)D_16D768.duration, 3.0f);
    eased = (((f32 (*)(s32)) *(s32 *)0x100598)((s32)((f32)D_16D768.time / (f32)D_16D768.duration * 32768.0f)) + 1.0f) * 0.5f;
    D_001656E8.distance = D_16D768.from_distance + (D_16D768.distance - D_16D768.from_distance) * t;
    D_001656E8.target.x = D_16D768.from.x + (D_16D768.x - D_16D768.from.x) * t;
    D_001656E8.target.y = D_16D768.from.y + (D_16D768.y - D_16D768.from.y) * t;
    D_001656E8.target.z = D_16D768.from.z + (D_16D768.z - D_16D768.from.z) * t;
    D_001656E8.offset.x = D_16D768.from_offset.x + (D_16D768.offset.x - D_16D768.from_offset.x) * t;
    D_001656E8.offset.y = D_16D768.from_offset.y + (D_16D768.offset.y - D_16D768.from_offset.y) * t;
    D_001656E8.offset.z = D_16D768.from_offset.z + (D_16D768.offset.z - D_16D768.from_offset.z) * t;
    D_001656E8.pitch = (s32)((f32)D_16D768.from_pitch + (f32)(D_16D768.pitch - D_16D768.from_pitch) * eased);
//{
    delta = (D_16D768.yaw - D_16D768.from_yaw) & 0xFFFF;
//|
    delta = (u16)(D_16D768.yaw - D_16D768.from_yaw);
//}
    if (delta < 0x8000) {
        D_001656E8.yaw = (s32)((f32)D_16D768.from_yaw + (f32)delta * eased);
    } else {
        D_001656E8.yaw = (s32)((f32)D_16D768.from_yaw - (f32)(0x10000 - delta) * eased);
    }
//{
    delta = (D_16D768.roll - D_16D768.from_roll) & 0xFFFF;
//|
    delta = (u16)(D_16D768.roll - D_16D768.from_roll);
//}
    if (delta < 0x8000) {
        D_001656E8.roll = (s32)((f32)D_16D768.from_roll + (f32)delta * t);
    } else {
        D_001656E8.roll = (s32)((f32)D_16D768.from_roll - (f32)(0x10000 - delta) * t);
    }
    if (--D_16D768.time <= 0) {
        D_16D768.duration = 0;
    }
}
