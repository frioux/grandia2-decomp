#include "common.h"
#include "snd_manager.h"

extern Table17FBD0 D_0017FBD0;

s32 func_0017BCE0(s32 key) {
    s32 i;
    Table17FBD0 *t = &D_0017FBD0;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return i;
        }
    }
    return -1;
}
