#include "common.h"
#include "snd_manager.h"

extern SndLimitTable gSndLimits;


s32 SndLimitGet(s32 key) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return t->entries[i].value;
        }
    }
    return -1;
}
