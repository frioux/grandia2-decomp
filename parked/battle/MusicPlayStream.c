/* Parked, MusicPlayStream. Score ~180: the argument register and the zero stores of the two requests are
 * ordered differently. */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB30;

void MusicPlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;

    mSdStop(SOUND_HANDLE_STREAM_A);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_A;
    D_0016CB30 = sound;
    request.unk8 = 0;
    request.unkC = 0;
    (*(s32 (**)(SdStreamRequest *))0x102220)(&request);
    volume.handle = SOUND_HANDLE_STREAM_A;
    volume.volume = 0xFF;
    volume.time = 0;
    mSdSetVolume(&volume);
}
