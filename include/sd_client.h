/* How the overlays call the main executable's sound driver. */
#ifndef SD_CLIENT_H
#define SD_CLIENT_H

#include "common.h"
#include "sd.h"
#include "slots.h"

#define mSdPlay ((s32 (*)(void *))*(s32 *)sdPlaySlot)
#define mSdPlayAt ((s32 (*)(void *))*(s32 *)sdPlayAt_3Slot)
#define mSdStop ((s32 (*)(s32))*(s32 *)sdStopSlot)
#define mSdGetStatus ((s32 (*)(s32, void *))*(s32 *)sdGetStatusSlot)
#define mSdPlayStream ((s32 (*)(void *))*(s32 *)sdPrepare_3Slot)
#define mSdLoadBank ((s32 (*)(void *))*(s32 *)sdLoadBankSlot)
#define mSdFlush ((s32 (*)(void))*(s32 *)sdFlushSlot)
#define mSdLoading ((s32 (*)(void))*(s32 *)sdLoading_2Slot)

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
    s32 lsn;        /* where on the disc it starts */
    s32 sectors;
} SdStreamRequest;

typedef struct {
    s32 unk0;
    s32 bank;
    void *data;
    void *unkC;
} SdBankRequest;

/* The stream and emitter calls, typed for their requests. */
#define sdPlayStreamRequest ((s32 (*)(SdStreamRequest *))*(s32 *)sdPrepare_3Slot)
#define sdPlayRequest ((s32 (*)(SdPlayRequest *))*(s32 *)sdPlaySlot)
#define sdPlayAt ((s32 (*)(SdPlayAtRequest *))*(s32 *)sdPlayAt_3Slot)
#define sdSetListener ((void (*)(f32 *, f32 *))*(s32 *)sdSetListener_3Slot)
#define sdPowf ((f32 (*)(f32, f32))*(s32 *)powfSlot)
#define sdSetDistanceScale ((s32 (*)(f32))*(s32 *)func_0027A8B0_3Slot)

#endif
