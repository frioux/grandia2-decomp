#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 btlMusicStream;
extern s32 btlFrameSeCount;
#pragma nosched

static inline void Play(s32 handle, s32 sound) {
    SdPlayRequest request;
    s32 (*play)(void *, s32);

    request.handle = handle;
    request.sound = sound;
    request.unk8 = 0;
    request.unkC = 0;
    request.unk10 = 0;
    play = sdPlay;
    play(&request, sound);
}

void SoundUpdate(void) {
    s8 status[8];

    {
        s32 (*get)(s32, void *) = mSdGetStatus;
        btlFrameSeCount = 0;
        get(SOUND_HANDLE_STREAM_A, status);
    }
    if (status[0] == 2) {
        Play(SOUND_HANDLE_STREAM_A, btlMusicStream);
    }
}
