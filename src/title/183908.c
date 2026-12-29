#include "common.h"
#include "snd_manager.h"

extern Table17FBD0 gSoundLimits;

s32 SoundLimitRemove(s32 key) {
    s32 i;
    Table17FBD0 *t = &gSoundLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            t->entries[i].key = 0;
            t->entries[i].value = 0;
        }
    }
    return 0;
}

s32 SoundLimitGet(s32 key) {
    s32 i;
    Table17FBD0 *t = &gSoundLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return t->entries[i].value;
        }
    }
    return -1;
}

s32 SoundLimitClear(void) {
    s32 i;
    Table17FBD0 *t = &gSoundLimits;

    for (i = 0; i < t->count; i++) {
        t->entries[i].key = -1;
        t->entries[i].value = 0;
    }
    return 0;
}
