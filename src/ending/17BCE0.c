#include "common.h"
#include "snd_manager.h"

extern SndLimitTable gSoundLimits;

s32 SoundLimitFind(s32 key) {
    s32 i;
    SndLimitTable *t = &gSoundLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return i;
        }
    }
    return -1;
}
