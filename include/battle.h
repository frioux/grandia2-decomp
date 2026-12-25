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

#endif
