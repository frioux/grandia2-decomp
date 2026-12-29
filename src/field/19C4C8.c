#include "common.h"
#include "snd_manager.h"

extern SndLimitTable gSndLimits;

s32 SndLimitSet(s32 key, s32 value) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == -1) {
            t->entries[i].key = key;
            t->entries[i].value = value;
            break;
        }
        if (t->entries[i].key == key) {
            t->entries[i].value = value;
            break;
        }
    }
    return -1;
}
