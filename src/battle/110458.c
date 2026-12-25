#include "common.h"
#include "battle.h"

void SoundSetVolume(s32 handle, s32 volume, s32 time) {
    SdVolumeRequest request = { handle, volume, time };

    mSdSetVolume(&request);
}
