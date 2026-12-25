#include "common.h"

typedef struct {
    s16 key;
    u16 value;
} Entry17FBD0;
typedef struct {
    s32 count;
    Entry17FBD0 entries[0x100];
} Table17FBD0;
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
