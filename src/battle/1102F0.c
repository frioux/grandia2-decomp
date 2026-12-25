#include "common.h"
#include "battle.h"

#pragma nosched

extern s32 D_0016CB30;

/* Plays a piece of music on the first stream and remembers its number. */
void MusicPlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;
    s32 (*play)(void *);

    mSdStop(SOUND_HANDLE_STREAM_A);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_A;
    D_0016CB30 = sound;
    play = mSdPlayStream;
    request.unk8 = 0;
    request.unkC = 0;
    play(&request);
    volume.volume = 0xFF;
    volume.handle = SOUND_HANDLE_STREAM_A;
    volume.time = 0;
    mSdSetVolume(&volume);
}

#pragma nosched

extern s32 D_0016CB34;

/* Plays a voice on the second stream and remembers its number. */
void VoicePlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;
    s32 (*play)(void *);

    mSdStop(SOUND_HANDLE_STREAM_B);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_B;
    D_0016CB34 = sound;
    play = mSdPlayStream;
    request.unk8 = 0;
    request.unkC = 0;
    play(&request);
    volume.volume = 0xFF;
    volume.handle = SOUND_HANDLE_STREAM_B;
    volume.time = 0;
    mSdSetVolume(&volume);
}
