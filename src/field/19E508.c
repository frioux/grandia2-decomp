#include "common.h"
#include "field_msg.h"
#include "sd.h"

extern SndManager D_00237238;

#define sdGetStatus (*(s32 (**)(s32, SdStatus *))0x10222C)
#define sdRelease (*(void (**)(s32))0x102240)

/* Starts or stops the looping sound of `sound`. */
s32 func_0019E508(s32 sound, s32 on) {
    SdStatus status;
    s32 i;

    if (sound != 0) {
        for (i = 0; i < D_00237238.emitterCount; i++) {
            SndEmitter *e = &D_00237238.emitters[i];

            if (e->sound == sound) {
                if (on != 0) {
                    if (e->flags & 1) {
                        return 1;
                    }
                    e->unk6 = 0;
                    e->flags |= 1;
                } else {
                    e->unk6 = 0;
                    {
                        s32 mask = ~1;
                        e->flags &= mask;
                    }
                    if (e->handle < 0) {
                        return 0;
                    }
                    sdGetStatus(e->handle, &status);
                    if (status.state > 0) {
                        sdRelease(e->handle);
                    }
                }
                return 1;
            }
        }
        return 0;
    }
}
