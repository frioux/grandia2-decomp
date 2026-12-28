#include "common.h"
#include "field_msg.h"
#include "sd.h"

extern SndManager D_00237238;

s32 SndSetVolume(s32 handle, s32 volume, s32 time);

#define sdGetStatus (*(s32 (**)(s32, SdStatus *))0x10222C)

void SndRestoreEmitters(void) {
    s32 i;
    s32 n = D_00237238.emitterCount;
    u8 unused[0x20]; /* the frame has room for it */
    SdStatus status;

    for (i = 0; i < n; i++) {
        SndEmitter *e = &D_00237238.emitters[i];

        if ((e->flags & 1) && e->handle != -1) {
            sdGetStatus(e->handle, &status);
            if (status.state > 0) {
                SndSetVolume(e->handle, 0xFF, 0);
            }
        }
    }
}
