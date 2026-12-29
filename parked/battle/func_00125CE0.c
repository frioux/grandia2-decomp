/* Parked: score 235. */
#include "common.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;
typedef struct  {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;
typedef struct  {
    s32 unk0;
    s32 bank;
    void *data;
    s32 unkC;
} SdBankRequest;
typedef struct  {
    u32 id;
    s32 gone;
    u8 pad8[0x40];
    s32 state;
    u8 pad4C[0xC];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
    u8 pad8C[0x1C];
    s32 facing;
    u8 padAC[0x14];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} BattleUnit;
extern BattleUnit btlUnits[];
extern u32 btlUnitMask;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;
struct BattleCamera {
    s32 time;
    s32 duration;
    void (*shot)(BattleCamera *, CameraShot *);
    Vec3f from;
    Vec3f from_offset;
    s32 from_pitch;
    s32 from_yaw;
    s32 from_roll;
    f32 from_distance;
    f32 x;
    f32 y;
    f32 z;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    Vec3f smooth_offset;
    u8 pad68[0xC];
    s32 smooth_pitch;
    s32 smooth_yaw;
    s32 unk7C;
    f32 smooth_distance;
};
struct CameraShot {
    s32 kind;
    s32 timer;
    s32 step;
    BattleUnit *actor;
    s32 unk10;
    Vec3f target;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    s32 fov;
    f32 unk40;
    s32 view;
    s32 view_unit;
};
extern CameraShot btlCameraShot;
extern BattleCamera btlCamera;

typedef struct  {
    s32 unk4;
    u32 flags;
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
    BattleCamera *camera = &btlCamera;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    camera->time = time;
    btlCameraShot.kind = 0;
    camera->duration = time;
    camera->from = btlCameraShot.target;
    *((Vec3f *) (&camera->x)) = camera->from;
    pitch = (u16) btlCameraShot.pitch;
    distance = btlCameraShot.distance;
    yaw = (u16) btlCameraShot.yaw;
    roll = (u16) btlCameraShot.roll;
    camera->from_offset = btlCameraShot.offset;
    camera->offset = camera->from_offset;
    D_00165778.flags = flags;
    camera->pitch = pitch;
    D_00165778.unk4 = unk4;
    camera->from_yaw = yaw;
    camera->yaw = yaw;
    camera->from_roll = roll;
    camera->roll = roll;
    camera->from_pitch = pitch;
    D_00165778.unk8 = 0.5f;
    camera->distance = distance;
    camera->from_distance = distance;
    camera->shot = func_00125DE0;
    do {
    }
    while (0);
    D_00165778.unkC = 0;
    D_00165778.unk10 = 0;
    D_00165778.unk14 = 0;
    D_00165778.unk18 = 0;
    D_00165778.unk1C = 0;
    D_00165778.unk20 = 0;
    D_00165778.unk24 = 0;
    D_00165778.unk30 = 0;
    do {
    }
    while (0);
    D_00165778.unk28 = 0;
    D_00165778.unk2C = 0;
}
