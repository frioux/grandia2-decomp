#include "common.h"

typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;
extern MapPathWork *D_002390EC;
extern s32 D_00246F14;
s32 MapPathStoreSmall(void) {
    s32 i;
    s32 slot;
    s32 ret;

    slot = -1;
    if ((u32)(D_00246F14 - 1) >= 0x40) {
        return -2;
    }
    for (i = 0; i < 8; i++) {
        if (D_002390EC->smallUsed[i] == 0) {
            slot = i;
            break;
        }
    }
    ret = -1;
    if (slot != -1) {
        D_002390EC->smallUsed[slot] = D_00246F14;
        for (i = 0; i < D_00246F14; i++) {
            D_002390EC->small[slot].x[i] = D_002390EC->px[i];
            D_002390EC->small[slot].y[i] = D_002390EC->py[i];
            D_002390EC->small[slot].z[i] = D_002390EC->pz[i];
        }
        ret = slot;
    }
    return ret;
}
