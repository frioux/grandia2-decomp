#include "common.h"
#include "field_msg.h"
#include "sd.h"
#include "slots.h"

extern SndManager gSndManager;

s32 SndSetVolume(s32 handle, s32 volume, s32 time);


void SndRestoreEmitters(void) {
    s32 i;
    s32 n = gSndManager.emitterCount;
    u8 unused[0x20]; /* the frame has room for it */
    SdStatus status;

    for (i = 0; i < n; i++) {
        SndEmitter *e = &gSndManager.emitters[i];

        if ((e->flags & 1) && e->handle != -1) {
            sdGetStatus(e->handle, &status);
            if (status.state > 0) {
                SndSetVolume(e->handle, 0xFF, 0);
            }
        }
    }
}
