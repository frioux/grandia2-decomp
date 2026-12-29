/* Types, globals and calls of BATTLE.BIN shared by its files. */
#ifndef BATTLE_H
#define BATTLE_H

#include "common.h"
#include "slots.h"

/* Calls into the main executable go through its tables (docs/binaries.md);
 * each name is the function the slot points to. */
/* likely njReleaseTexture: main names are in alphabetical order */
#define mReleaseTexture (((s32 (**)(void *))njReleaseTextureSlot)[0])
#define mSdPlay (((s32 (**)(void *))sdPlaySlot)[0])
#define mSdPlayAt (((s32 (**)(void *))sdPlayAt_3Slot)[0])
#define mSdStop (((s32 (**)(s32))sdStopSlot)[0])
#define mSdGetStatus (((s32 (**)(s32, void *))sdGetStatusSlot)[0])
#define mSdPlayStream (((s32 (**)(void *))sdPrepare_3Slot)[0])
#define mSdLoadBank (((s32 (**)(void *))sdLoadBankSlot)[0])
#define mSdFlush (((s32 (**)(void))sdFlushSlot)[0])
#define mSdLoading (((s32 (**)(void))sdLoading_2Slot)[0])
#define mDebugPrint (((s32 (**)(s32, const char *, ...))njPrintSlot)[0])
#define mSystemSync (((s32 (**)(void))njWaitVSyncSlot)[0])
#define mMemCopy4 (((s32 (**)(void *, void *, s32))njMemCopy4Slot)[0])
#define mMemCopy32 (((s32 (**)(void *, void *, s32))njMemCopy32Slot)[0])
#define mAlloc (((void *(**)(s32))memAllocSlot)[0])
#define mAllocFree (((s32 (**)(void *))memFreeSlot)[0])

/* Requests of the main executable's sound driver (docs/voice-hooks.md). */
typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;

typedef struct {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;

typedef struct {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;

typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;

typedef struct {
    s32 unk0;
    s32 bank;
    void *data;
    void *unkC;
} SdBankRequest;

#define SOUND_HANDLE_STREAM_A 0x7E
#define SOUND_HANDLE_STREAM_B 0x7D

/* One of the twelve fighters on the field: the party first (0 to 3). */
#define BATTLE_UNITS 12

typedef struct {
    u32 id;             /* +0x0 its index, 0 to 11 */
    s32 gone;           /* +0x4 */
    s32 flags;          /* +0x8 */
    f32 unkC;
    u8 pad10[0x38];
    s32 state;          /* +0x48 0x40 and up while on the field */
    u8 pad4C[0xC];
    u32 target;         /* +0x58 index of the unit aimed at */
    u8 pad5C[0x24];
    f32 position[3];    /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;         /* +0xA8 an angle, 0x10000 to the turn */
    u8 padAC[0x14];
    s32 action;         /* +0xC0 */
    u8 padC4[4];
    f32 gauge;          /* +0xC8 */
    u8 padCC[0x254 - 0xCC];
} BattleUnit;

extern BattleUnit btlUnits[];
extern u32 btlUnitMask; /* bit i: unit i is in the fight (likely) */

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;

/* The camera move in progress (btlCamera): from one view to another over
 * `duration` frames; the shot function sets the view to end at. Angles are
 * 0x10000 to the turn. */
struct BattleCamera {
    s32 time;           /* +0x0 frames left */
    s32 duration;
    void (*shot)(BattleCamera *, CameraShot *);
    Vec3f from;         /* +0xC */
    Vec3f from_offset;  /* +0x18 */
    s32 from_pitch;     /* +0x24 */
    s32 from_yaw;
    s32 from_roll;
    f32 from_distance;
    f32 x;              /* +0x34 the point looked at */
    f32 y;
    f32 z;
    Vec3f offset;       /* +0x40 */
    s32 pitch;          /* +0x4C */
    s32 yaw;            /* +0x50 */
    s32 roll;           /* +0x54 (likely: the shots set it to 0) */
    f32 distance;       /* +0x58 */
    /* what shots that follow the fight keep between frames */
    Vec3f smooth_offset; /* +0x5C */
    u8 pad68[0xC];
    s32 smooth_pitch;   /* +0x74 */
    s32 smooth_yaw;     /* +0x78 */
    s32 unk7C;
    f32 smooth_distance; /* +0x80 */
};

/* The camera director (btlCameraShot): which shot runs, and the view as it is. */
struct CameraShot {
    s32 kind;           /* +0x0 */
    s32 timer;          /* +0x4 */
    s32 step;           /* +0x8 0 on the first frame of the shot */
    BattleUnit *actor;  /* +0xC */
    s32 unk10;
    Vec3f target;       /* +0x14 */
    Vec3f offset;       /* +0x20 */
    s32 pitch;          /* +0x2C */
    s32 yaw;
    s32 roll;
    f32 distance;       /* +0x38 */
    s32 fov;            /* +0x3C */
    f32 unk40;
    s32 view;           /* +0x44 cycles 0-3 */
    s32 view_unit;      /* +0x48 */
};

extern CameraShot btlCameraShot;
extern BattleCamera btlCamera;
/* One of the sixteen spark effects (btlSparks). */
typedef struct {
    void *data;             /* its pieces */
    s32 type;
    f32 x, y, z;            /* +0x8 */
    u8 pad14[8];
    void (*update)(s32);    /* +0x1C */
} SparkSlot;

extern SparkSlot btlSparks[];

#endif
