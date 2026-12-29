/*
 * Setting a sound's volume (alone: built without the first scheduling pass).
 */
#pragma nosched

#include "common.h"
#include "field_msg.h"
#include "slots.h"

s32 SndLimitGet(s32 type);

/* Sets a handle's volume, capped by the sound type's limit. */
s32 SndSetVolume(s32 handle, s32 volume, s32 time) {
    struct {
        s32 handle;
        s32 volume;
        s32 fade;
        s32 unused;
    } request;
    SdStatus status;
    s32 limit;

    request.handle = handle;
    request.fade = time;
    request.volume = volume;
    if (sdGetStatus(handle, &status) != -3) {
        limit = SndLimitGet((s8)status.attr);
        if (limit >= 0 && limit < volume) {
            request.volume = limit;
        }
        return sdSetVolume(&request);
    }
}
