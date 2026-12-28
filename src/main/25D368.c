#include "common.h"

typedef struct {
    s32 unk0;
    u32 count;
} T;
extern T *njCurrentTexList;
extern u32 D_002E6D28;

s32 njSetTextureNum(u32 n) {
    if (njCurrentTexList == 0) {
    fail:
        return -1;
    }
    if (njCurrentTexList->count < n) {
        goto fail;
    }
    D_002E6D28 = n;
    return 1;
}
