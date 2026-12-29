/* Parked: score 320. As SePlay, with handles 0x40-0x5F. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk10;
    s32 unk8;
    s32 unkC;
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
extern s32 btlHeldSeHandle;
extern s32 btlFrameSeCount;
extern s32 btlFrameSeList[];

s32 SePlayHeld(s32 sound, f32 *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;
    if (btlFrameSeCount >= 0x10) {
        return -1;
    }
    for (i = 0; i < btlFrameSeCount; i++) {
        if (btlFrameSeList[i] == sound) {
            return -1;
        }
    }
    btlFrameSeList[btlFrameSeCount] = sound;
    btlFrameSeCount++;
    btlHeldSeHandle++;
    if (btlHeldSeHandle >= 0x60) {
        btlHeldSeHandle = 0x40;
    }
    do {
        if (position == ((void *) 0)) {
            request.sound = sound;
            request.handle = btlHeldSeHandle;
            request.unk10 = 0;
            request.unk8 = 0;
            do {
            }
            while (0);
            request.unkC = 0;
            if (sdPlay(&request) != 0) {
                ((s32 (**)(s32)) sdStopSlot)[0](btlHeldSeHandle);
            }
        } else {
            at.sound = sound;
            at.handle = btlHeldSeHandle;
            do {
                at.position[0] = position[0];
            }
            while (0);
            at.position[1] = position[1];
            do {
            }
            while (0);
            at.position[2] = position[2];
            if (((s32 (**)()) sdPlayAt_3Slot)[0]() != 0) {
                ((s32 (**)(s32)) sdStopSlot)[0](btlHeldSeHandle);
            }
        }
        volume.volume = 0xFF;
        volume.handle = btlHeldSeHandle;
    }
    while (0);
    volume.time = 0;
    sdSetVolume(&volume);
    return btlHeldSeHandle;
}
