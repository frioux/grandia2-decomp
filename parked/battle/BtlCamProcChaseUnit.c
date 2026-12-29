/* Parked: score 470. Registers in the first frames. */
#include "common.h"
#pragma oldas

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
    f32 position[3];
    u8 padC[0x248];
} UnitPosition;
extern UnitPosition btlUnitPositions[];
extern s32 D_00165730;
extern f32 D_0016D7EC;
extern f32 D_0016D7F0;
extern f32 D_0016D7F4;

void BtlCamProcChaseUnit(BattleCamera *camera, CameraShot *shot) {
    f32 *position;
    BattleUnit *unit;
    f32 dx;
    f32 dz;
    do {
        if (shot->step < 2) {
            if (shot->step == 0) {
                shot->kind |= 0x2000;
                camera->offset.y = 200.0f;
                D_0016D7F0 = (D_0016D7EC = (D_0016D7F4 = 0.0f));
                shot->step = 1;
            }
            position = btlUnitPositions[D_00165730].position;
            camera->x = position[0];
            camera->y = position[1] + 100.0f;
            camera->z = position[2];
            camera->offset.x = position[0] * 0.7f;
            camera->offset.z = position[2] + 800.0f;
            if (camera->duration == 0) {
                shot->step++;
            }
        } else {
            unit = &btlUnits[btlCameraShot.view_unit];
            dx = (unit->position[0] * 0.7f) - camera->offset.x;
            dz = (unit->position[2] + 800.0f) - camera->offset.z;
            if (__builtin_fabsf(dx) < 100.0f) {
                if (D_0016D7EC > 0.0f) {
                    D_0016D7EC -= 0.05f;
                    if (D_0016D7EC < 0.0f) {
                        D_0016D7EC = 0.0f;
                    }
                } else {
                    D_0016D7EC += 0.05f;
                    if (D_0016D7EC > 0.0f) {
                        D_0016D7EC = 0.0f;
                    }
                }
            } else
                if (dx > 0.0f) {
                D_0016D7EC += 0.05f;
                if (D_0016D7EC > 2.0f) {
                    D_0016D7EC = 2.0f;
                }
            } else {
                D_0016D7EC -= 0.05f;
                if (D_0016D7EC < (-2.0f)) {
                    D_0016D7EC = -2.0f;
                }
            }
            if (__builtin_fabsf(dz) < 100.0f) {
                if (D_0016D7F0 > 0.0f) {
                    D_0016D7F0 -= 0.05f;
                    if (D_0016D7F0 < 0.0f) {
                        D_0016D7F0 = 0.0f;
                    }
                } else {
                    D_0016D7F0 += 0.05f;
                    if (D_0016D7F0 > 0.0f) {
                        D_0016D7F0 = 0.0f;
                    }
                }
            } else
                if (dz > 0.0f) {
                D_0016D7F0 += 0.05f;
                if (D_0016D7F0 > 4.0f) {
                    D_0016D7F0 = 4.0f;
                }
            } else {
                D_0016D7F0 -= 0.05f;
                if (D_0016D7F0 < (-4.0f)) {
                    D_0016D7F0 = -4.0f;
                }
            }
            camera->offset.x += D_0016D7EC;
            camera->offset.z += D_0016D7F0;
            position = btlUnitPositions[btlCameraShot.view_unit].position;
            dx = position[0] - camera->x;
            if (__builtin_fabsf(dx) < 50.0f) {
                if (D_0016D7F4 > 0.0f) {
                    D_0016D7F4 -= 1.0f;
                    if (D_0016D7F4 < 0.0f) {
                        D_0016D7F4 = 0.0f;
                    }
                } else {
                    D_0016D7F4 += 1.0f;
                    if (D_0016D7F4 > 0.0f) {
                        D_0016D7F4 = 0.0f;
                    }
                }
            } else
                if (dx > 0.0f) {
                D_0016D7F4 += 6.0f;
                if (D_0016D7F4 > 150.0f) {
                    D_0016D7F4 = 150.0f;
                }
            } else {
                D_0016D7F4 -= 6.0f;
                if (D_0016D7F4 < (-150.0f)) {
                    D_0016D7F4 = -150.0f;
                }
            }
            camera->x += (dx + D_0016D7F4) * 0.05f;
            camera->y = position[1] + 100.0f;
            camera->z += (position[2] - camera->z) * 0.05f;
        }
    }
    while (0);
    camera->roll = (s32) (D_0016D7F4 * 5.0f);
}
