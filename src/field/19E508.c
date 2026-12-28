#include "common.h"
#include "field_msg.h"
#include "sd.h"
#include "slots.h"

extern SndManager gSndManager;


/* Starts or stops the looping sound of `sound`. */
s32 SndSetLoop(s32 sound, s32 on) {
    SdStatus status;
    s32 i;

    if (sound != 0) {
        for (i = 0; i < gSndManager.emitterCount; i++) {
            SndEmitter *e = &gSndManager.emitters[i];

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
                        sdStop(e->handle);
                    }
                }
                return 1;
            }
        }
        return 0;
    }
}
