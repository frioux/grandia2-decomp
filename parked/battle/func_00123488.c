/* Parked: score 350. The loop over the units keeps its pointer 8 past the unit. */
#include "common.h"
#pragma cc 991111-01
/* G: 8 */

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
    s32 id;
    u32 partner;
    u32 flags;
    u8 pad[0x248];
} Unit00123488;
typedef struct  {
    s32 flags;
    f32 now;
    f32 step;
    f32 target;
} Dim00123488;
extern Unit00123488 D_00161B18_[] asm("btlUnits");
extern Dim00123488 btlLightFade;
extern s32 btlFogPending;
extern void EnvStageSetFlags(s32);
extern void EnvSkySetBrightness(f32);
extern s32 BtlAreaTargetMask(Unit00123488 *);

void BtlLightFadeStart(Unit00123488 *unit, s32 flags, s32 frames, f32 target) {
    s32 i;
    u32 bit;
    s32 aimed;
    Unit00123488 *other;
    btlLightFade.target = target;
    btlLightFade.flags = flags;
    if (flags & 0x10) {
        EnvStageSetFlags(0x11);
        EnvSkySetBrightness(1.0f);
        btlFogPending = 1;
    } else {
        EnvStageSetFlags(1);
    }
    if (frames <= 0) {
        frames = 1;
    }
    if (flags & 1) {
        for (i = 0; i < 12; i++) {
            D_00161B18_[i].flags &= ~0x10;
        }
        if (unit != ((void *) 0)) {
            unit->flags |= 0x10;
            if (unit->partner != 0) {
                D_00161B18_[unit->partner].flags |= 0x10;
            }
            aimed = BtlAreaTargetMask(unit);
            for (bit = 0x800, other = &D_00161B18_[11]; bit != 0; bit >>= 1, other--) {
                if (aimed & bit) {
                    other->flags |= 0x10;
                    if (other->partner != 0) {
                        D_00161B18_[other->partner].flags |= 0x10;
                    }
                }
            }
        }
        btlLightFade.step = (btlLightFade.target - btlLightFade.now) / ((f32) frames);
    } else {
        btlLightFade.step = (1.0f - btlLightFade.now) / ((f32) frames);
    }
}
