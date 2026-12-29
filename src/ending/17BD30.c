#include "common.h"
#include "snd_manager.h"

extern Table17FBD0 D_0017FBD0;

s32 func_0017BD30(s32 key, s32 value) {
    s32 i;
    Table17FBD0 *t = &D_0017FBD0;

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
