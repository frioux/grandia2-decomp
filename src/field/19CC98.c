#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;

s32 SndSetEmitterValue(s32 id, s32 value) {
    s32 i;
    SndEmitter *e;
    s32 n = gSndManager.emitterCount;

    for (i = 0; i < n; i++) {
        e = &gSndManager.emitters[i];
        if (e->id == id) {
            e->state = value;
            return 1;
        }
    }
    return 0;
}
