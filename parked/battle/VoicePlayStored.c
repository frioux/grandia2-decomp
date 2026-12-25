/* Parked: score 20, two registers. */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB34;

static inline void Play(s32 handle, s32 sound) {
    SdPlayRequest request;
    s32 (*play)(void *);

    request.handle = handle;
    request.sound = sound;
    request.unk10 = 0;
    request.unk8 = 0;
    request.unkC = 0;
    play = mSdPlay;
    play(&request);
}

void VoicePlayStored(void) {
    if (D_0016CB34 != 0) {
        Play(SOUND_HANDLE_STREAM_B, D_0016CB34);
        D_0016CB34 = 0;
    }
}
