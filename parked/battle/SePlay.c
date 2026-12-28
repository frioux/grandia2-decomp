/* Parked: score 330. The handle counter and the position copy are scheduled differently. */
#include "common.h"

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
extern BattleUnit D_00161B18[];
extern u32 D_00164EC8;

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
extern CameraShot D_001656E8;
extern BattleCamera D_16D768;
extern s32 D_0016CB38;
extern s32 D_0016CB44;
extern s32 D_0016CB48[];

s32 SePlay(s32 sound, f32 *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;
    if (D_0016CB44 >= 0x10) {
        return -1;
    }
    for (i = 0; i < D_0016CB44; i++) {
        if (D_0016CB48[i] == sound) {
            return -1;
        }
    }
    D_0016CB48[D_0016CB44] = sound;
    D_0016CB44++;
    D_0016CB38++;
    if (D_0016CB38 >= 0x40) {
        D_0016CB38 = 0;
    }
    do {
        if (position == ((void *) 0)) {
            request.sound = sound;
            request.handle = D_0016CB38;
            request.unk10 = 0;
            request.unk8 = 0;
            do {
            }
            while (0);
            request.unkC = 0;
            if (((s32 (**)(void *)) 0x102238)[0](&request) != 0) {
                ((s32 (**)(s32)) 0x102240)[0](D_0016CB38);
            }
        } else {
            at.sound = sound;
            at.handle = D_0016CB38;
            do {
                at.position[0] = position[0];
            }
            while (0);
            at.position[1] = position[1];
            do {
            }
            while (0);
            at.position[2] = position[2];
            if (((s32 (**)()) 0x10223C)[0]() != 0) {
                ((s32 (**)(s32)) 0x102240)[0](D_0016CB38);
            }
        }
        volume.volume = 0xFF;
        volume.handle = D_0016CB38;
    }
    while (0);
    volume.time = 0;
    ((s32 (**)(void *)) 0x10221C)[0](&volume);
    return D_0016CB38;
}
