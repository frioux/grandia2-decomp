#include "common.h"
#include "snd_manager.h"

extern SndLimitTable D_00237248;

s32 SndLimitRemove(s32 key) {
    s32 i;
    SndLimitTable *t = &D_00237248;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            t->entries[i].key = 0;
            t->entries[i].value = 0;
        }
    }
    return 0;
}
