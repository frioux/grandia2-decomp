#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern s32 SoundLimitGet(s32);

void SoundSetVolume(s32 handle, s32 volume, s32 time) {
    SdVolumeRequest request = { handle, volume, time };
    SoundStatus status;
    s32 limit;
    s32 level;

    /* matching quirk: the volume asked for is read through its address,
       and the parameter is touched */
    level = *&volume;
    volume++;
    volume--;
    mSdGetStatus(handle, &status);
    limit = SoundLimitGet(status.bank);
    if (limit >= 0 && limit < level) {
        request.volume = limit;
    }
    sdSetVolume(&request);
}
