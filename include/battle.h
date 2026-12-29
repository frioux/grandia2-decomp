/* Types, globals and calls of BATTLE.BIN shared by its files. */
#ifndef BATTLE_H
#define BATTLE_H

#include "common.h"
#include "btl_actor.h"
#include "btl_camera.h"
#include "slots.h"
#include "sd_client.h"

/* Calls into the main executable go through its tables (docs/binaries.md);
 * each name is the function the slot points to. */
/* likely njReleaseTexture: main names are in alphabetical order */
#define mReleaseTexture (((s32 (**)(void *))njReleaseTextureSlot)[0])
#define mDebugPrint (((s32 (**)(s32, const char *, ...))njPrintSlot)[0])
#define mSystemSync (((s32 (**)(void))njWaitVSyncSlot)[0])
#define mMemCopy4 (((s32 (**)(void *, void *, s32))njMemCopy4Slot)[0])
#define mMemCopy32 (((s32 (**)(void *, void *, s32))njMemCopy32Slot)[0])
#define mAlloc (((void *(**)(s32))memAllocSlot)[0])
#define mAllocFree (((s32 (**)(void *))memFreeSlot)[0])

#define SOUND_HANDLE_STREAM_A 0x7E
#define SOUND_HANDLE_STREAM_B 0x7D

typedef NJS_VECTOR Vec3f;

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
