#include "common.h"
#include "battle.h"
#include "btl_actor.h"

void SoundSetVolume(s32 handle, s32 volume, s32 time) {
    SdVolumeRequest request = { handle, volume, time };

    sdSetVolume(&request);
}
