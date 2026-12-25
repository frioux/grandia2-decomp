/* Types, globals and calls of BATTLE.BIN shared by its files. */
#ifndef BATTLE_H
#define BATTLE_H

#include "common.h"

/* Calls into the main executable go through its tables (docs/binaries.md);
 * each name is the function the slot points to. */
/* likely njReleaseTexture: main names are in alphabetical order */
#define mReleaseTexture (((s32 (**)(void *))0x1008AC)[0])
#define mSdPlay (((s32 (**)(void *))0x102238)[0])
#define mSdPlayAt (((s32 (**)(void *))0x10223C)[0])
#define mSdStop (((s32 (**)(s32))0x102240)[0])
#define mSdSetVolume (((s32 (**)(void *))0x10221C)[0])
#define mSdGetStatus (((s32 (**)(s32, void *))0x10222C)[0])
#define mSdPlayStream (((s32 (**)(void *))0x102220)[0])
#define mSdLoadBank (((s32 (**)(void *))0x102248)[0])
#define mSdFlush (((s32 (**)(void))0x102250)[0])
#define mSdLoading (((s32 (**)(void))0x10224C)[0])
#define mDebugPrint (((s32 (**)(s32, const char *, ...))0x100810)[0])
#define mSystemSync (((s32 (**)(void))0x100AB0)[0])
#define mMemCopy4 (((s32 (**)(void *, void *, s32))0x1007B8)[0])
#define mMemCopy32 (((s32 (**)(void *, void *, s32))0x1007B4)[0])
#define mAlloc (((void *(**)(s32))0x1017A8)[0])
#define mAllocFree (((s32 (**)(void *))0x101798)[0])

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
    s32 unkC;
} SdBankRequest;

#define SOUND_HANDLE_STREAM_A 0x7E
#define SOUND_HANDLE_STREAM_B 0x7D

/* One of the twelve fighters on the field: the party first (0 to 3). */
#define BATTLE_UNITS 12

typedef struct {
    u32 id;             /* +0x0 its index, 0 to 11 */
    s32 gone;           /* +0x4 */
    u8 pad8[0x40];
    s32 state;          /* +0x48 0x40 and up while on the field */
    u8 pad4C[0xC];
    u32 target;         /* +0x58 index of the unit aimed at */
    u8 pad5C[0x24];
    f32 position[3];    /* +0x80 */
    u8 pad8C[0x34];
    s32 action;         /* +0xC0 */
    u8 padC4[4];
    f32 gauge;          /* +0xC8 */
    u8 padCC[0x254 - 0xCC];
} BattleUnit;

extern BattleUnit D_00161B18[];
extern u32 D_00164EC8; /* bit i: unit i is in the fight (likely) */

/* The battle camera: what it looks at, and from where. Angles are 0x10000 to
 * the turn. */
typedef struct {
    u8 pad0[0x34];
    f32 x;              /* +0x34 */
    f32 y;
    f32 z;
    u8 pad40[0xC];
    s32 pitch;          /* +0x4C */
    s32 yaw;            /* +0x50 */
    s32 roll;           /* +0x54 (likely: always set to 0 by the shots) */
    f32 distance;       /* +0x58 */
} BattleCamera;

/* A camera shot in progress, run once a frame. */
typedef struct {
    s32 unk0;
    s32 timer;          /* +0x4 */
    s32 step;           /* +0x8 0 on the first frame */
    BattleUnit *actor;  /* +0xC */
} CameraShot;

#endif
