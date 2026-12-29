#include "common.h"
#include "snd_manager.h"

extern SndLimitTable gSndLimits;

s32 SndLimitRemove(s32 key) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            t->entries[i].key = 0;
            t->entries[i].value = 0;
        }
    }
    return 0;
}
