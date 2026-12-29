/* The sound manager's volume call, built without the first scheduling pass. */
#include "common.h"
#pragma nosched
#include "slots.h"
#include "snd_manager.h"
#include "sd.h"

/* sdGetStatus's answer for a handle the driver does not have */
#define SD_NO_HANDLE -3

s32 SoundLimitGet(s32 key);

/* sets a handle's volume, capped by the sound bank's limit */
s32 SoundSetVolume(s32 handle, s32 volume, s32 time) {
    s32 request[4];
    SdStatus status;
    s32 limit;

    request[0] = handle;
    request[2] = time;
    request[1] = volume;
    if (sdGetStatus(handle, &status) != SD_NO_HANDLE) {
        limit = SoundLimitGet((s8)status.attr);
        if (limit >= 0 && limit < volume) {
            request[1] = limit;
        }
        return sdSetVolume(request);
    }
}
