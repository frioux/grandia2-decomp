/* Parked, VoicePlayStored. Score 20: only the store of request.handle comes last instead of second. */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB34;

void VoicePlayStored(void) {
    if (D_0016CB34 != 0) {
        SdPlayRequest request;

        request.handle = SOUND_HANDLE_STREAM_B;
        request.sound = D_0016CB34;
        request.unk10 = 0;
        request.unk8 = 0;
        request.unkC = 0;

        mSdPlay(&request);
        D_0016CB34 = 0;
    }
}
