#pragma nosched
#include "common.h"
#include "field_msg.h"

s32 func_0019C5A0(s32 type);

#define sdSetVolume (*(s32 (**)(void *))0x10221C)

/* Sets a handle's volume, capped by the sound type's limit. */
s32 SndSetVolume(s32 handle, s32 volume, s32 time) {
    s32 request[4];
    SdStatus status;
    s32 limit;

    request[0] = handle;
    request[2] = time;
    request[1] = volume;
    if (sdGetStatus(handle, &status) != -3) {
        limit = func_0019C5A0((s8)status.unk2);
        if (limit >= 0 && limit < volume) {
            request[1] = limit;
        }
        return sdSetVolume(request);
    }
}
