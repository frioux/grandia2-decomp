#include "common.h"
#pragma nosched
#include "field_msg.h"
#include "slots.h"

s32 SoundLimitGet(s32 type);


/* Sets a handle's volume, capped by the sound type's limit. */
s32 SoundSetVolume(s32 handle, s32 volume, s32 time) {
    s32 request[4];
    SdStatus status;
    s32 limit;

    request[0] = handle;
    request[2] = time;
    request[1] = volume;
    if (sdGetStatus(handle, &status) != -3) {
        limit = SoundLimitGet((s8)status.attr);
        if (limit >= 0 && limit < volume) {
            request[1] = limit;
        }
        return sdSetVolume(request);
    }
}
