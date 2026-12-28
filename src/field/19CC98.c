#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;

s32 SndSetEmitterValue(s32 id, s32 value) {
    s32 i;
    SndEmitter *e;
    s32 n = D_00237238.emitterCount;

    for (i = 0; i < n; i++) {
        e = &D_00237238.emitters[i];
        if (e->sound == id) {
            e->unk6 = value;
            return 1;
        }
    }
    return 0;
}
