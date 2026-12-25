/* Parked, SoundUpdate. Score 220. */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB30;
extern s32 D_0016CB44;

void SoundUpdate(void) {
    s8 status[8];

    D_0016CB44 = 0;
    mSdGetStatus(SOUND_HANDLE_STREAM_A, status);
    if (status[0] == 2) {
        SdPlayRequest request;

        request.sound = D_0016CB30;
        request.handle = SOUND_HANDLE_STREAM_A;
        request.unk8 = 0;
        request.unk10 = 0;
        request.unkC = 0;

        mSdPlay(&request);
    }
}
