#include "common.h"

typedef struct {
    s32 unk0;
    u32 count;
} T;
extern T *gphLightList;
extern u32 D_002E6D28;

s32 func_0025D368(u32 n) {
    if (gphLightList == 0) {
    fail:
        return -1;
    }
    if (gphLightList->count < n) {
        goto fail;
    }
    D_002E6D28 = n;
    return 1;
}
