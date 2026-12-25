#include "common.h"

typedef struct {
    s16 key;
    u16 value;
} Entry17FBD0;
typedef struct {
    s32 count;
    Entry17FBD0 entries[0x100];
} Table17FBD0;
extern Table17FBD0 D_0018C9C0;

s32 func_00183908(s32 key) {
    s32 i;
    Table17FBD0 *t = &D_0018C9C0;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            t->entries[i].key = 0;
            t->entries[i].value = 0;
        }
    }
    return 0;
}

s32 func_00183958(s32 key) {
    s32 i;
    Table17FBD0 *t = &D_0018C9C0;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return t->entries[i].value;
        }
    }
    return -1;
}

s32 func_001839B0(void) {
    s32 i;
    Table17FBD0 *t = &D_0018C9C0;

    for (i = 0; i < t->count; i++) {
        t->entries[i].key = -1;
        t->entries[i].value = 0;
    }
    return 0;
}
