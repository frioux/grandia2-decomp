/* The sound manager's volume call; the title program's is written differently. */
#include "common.h"
#include "slots.h"
#include "snd_manager.h"
#include "sd_client.h"

s32 SoundLimitGet(s32 key);

/* sets a handle's volume, capped by the sound bank's limit */
void SoundSetVolume(s32 handle, s32 volume, s32 time) {
    SdVolumeRequest request = { handle, volume, time };
    SndStatus status;
    s32 limit;
    s32 level;

    /* matching quirk: the volume asked for is read through its address,
       and the parameter is touched */
    level = *&volume;
    volume++;
    volume--;
    sdGetStatus(handle, &status);
    limit = SoundLimitGet(status.bank);
    if (limit >= 0 && limit < level) {
        request.volume = limit;
    }
    sdSetVolume(&request);
}
