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
    E *e;
    u32 i;

    if (D_002E6D18 == 0) {
        return 0;
    }
    e = D_002E6D18->items;
    for (i = 0; i < D_002E6D18->count; i++, e++) {
        if (*e->p == id) {
            return D_002E6D18->count;
        }
    }
    return 0;
}

