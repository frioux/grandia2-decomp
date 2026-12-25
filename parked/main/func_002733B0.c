/* 225: the disc tests the count once before the loop, ours twice. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 *p;
} E;
typedef struct {
    E *items;
    u32 count;
} T;
extern T *D_002E6D18;

s32 func_002733B0(s32 id) {
    u32 n;
    u32 i;
    E *e;

    if (D_002E6D18 == 0) {
        return 0;
    }
    n = D_002E6D18->count;
    if (n != 0) {
        e = D_002E6D18->items;
        for (i = 0; i < n; i++) {
            if (*e[i].p == id) {
                return n;
            }
        }
    }
    return 0;
}
