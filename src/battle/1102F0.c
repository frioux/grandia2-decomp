#include "common.h"
#include "battle.h"
#include "btl_actor.h"

#pragma nosched

extern s32 btlMusicStream;

/* Plays a piece of music on the first stream and remembers its number. */
void MusicPlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;
    s32 (*play)(void *);

    mSdStop(SOUND_HANDLE_STREAM_A);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_A;
    btlMusicStream = sound;
    play = mSdPlayStream;
    request.lsn = 0;
    request.sectors = 0;
    play(&request);
    volume.volume = 0xFF;
    volume.handle = SOUND_HANDLE_STREAM_A;
    volume.time = 0;
    sdSetVolume(&volume);
}

extern s32 btlVoiceStream;

/* Plays a voice on the second stream and remembers its number. */
void VoicePlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;
    s32 (*play)(void *);

    mSdStop(SOUND_HANDLE_STREAM_B);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_B;
    btlVoiceStream = sound;
    play = mSdPlayStream;
    request.lsn = 0;
    request.sectors = 0;
    play(&request);
    volume.volume = 0xFF;
    volume.handle = SOUND_HANDLE_STREAM_B;
    volume.time = 0;
    sdSetVolume(&volume);
}
