#include "common.h"
#include "snd_manager.h"

extern Table17FBD0 gSoundLimits;

s32 SoundLimitFind(s32 key) {
    s32 i;
    Table17FBD0 *t = &gSoundLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return i;
        }
    }
    return -1;
}
