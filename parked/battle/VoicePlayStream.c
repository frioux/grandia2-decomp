/* Parked, VoicePlayStream. The twin of func_001102F0 (see there). */
#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB34;

void VoicePlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;

    mSdStop(SOUND_HANDLE_STREAM_B);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_B;
    D_0016CB34 = sound;
    request.unk8 = 0;
    request.unkC = 0;
    (*(s32 (**)(SdStreamRequest *))0x102220)(&request);
    volume.handle = SOUND_HANDLE_STREAM_B;
    volume.volume = 0xFF;
    volume.time = 0;
    mSdSetVolume(&volume);
}
