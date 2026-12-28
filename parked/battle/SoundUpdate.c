/* Parked: score 10, the sound of the request is in a0, a1 on the disc. */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB30;
extern s32 D_0016CB44;

static inline void Play(s32 handle, s32 sound) {
    SdPlayRequest request;
    s32 (*play)(void *);

    request.handle = handle;
    request.unk8 = 0;
    request.sound = sound;
    request.unkC = 0;
    request.unk10 = 0;
    play = mSdPlay;
    play(&request);
}

void SoundUpdate(void) {
    s8 status[8];

    {
        s32 (*get)(s32, void *) = mSdGetStatus;
        D_0016CB44 = 0;
        get(SOUND_HANDLE_STREAM_A, status);
    }
    if (status[0] == 2) {
        Play(SOUND_HANDLE_STREAM_A, D_0016CB30);
    }
}
