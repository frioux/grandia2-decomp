#include "common.h"
#include "battle.h"

typedef struct {
    u32 flags;          /* +0x0 */
    s32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} CameraPath;

extern CameraPath D_00165778;
extern void func_00125DE0(BattleCamera *, CameraShot *);

void func_00125CE0(u32 flags, s32 unk4, s32 time) {
    BattleCamera *camera = &D_16D768;
    s32 pitch, yaw, roll;
    f32 distance;

    camera->time = time;
    D_001656E8.kind = 0;
    camera->duration = time;
    camera->from = D_001656E8.target;
    *(Vec3f *)&camera->x = camera->from;
    pitch = (u16)D_001656E8.pitch;
    distance = D_001656E8.distance;
    yaw = (u16)D_001656E8.yaw;
    roll = (u16)D_001656E8.roll;
    camera->from_offset = D_001656E8.offset;
    camera->offset = camera->from_offset;
    D_00165778.flags = flags;
    camera->pitch = pitch;
    camera->yaw = yaw;
    camera->roll = roll;
    D_00165778.unk4 = unk4;
    camera->from_pitch = pitch;
    camera->from_yaw = yaw;
    camera->from_roll = roll;
    D_00165778.unk8 = 0.5f;
    camera->distance = distance;
    camera->from_distance = distance;
    camera->shot = func_00125DE0;
    D_00165778.unkC = 0;
    D_00165778.unk10 = 0;
    D_00165778.unk14 = 0;
    D_00165778.unk18 = 0;
    D_00165778.unk1C = 0;
    D_00165778.unk20 = 0;
    D_00165778.unk24 = 0;
    D_00165778.unk30 = 0;
    D_00165778.unk28 = 0;
    D_00165778.unk2C = 0;
}
