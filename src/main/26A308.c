#include "common.h"

extern void thModelCacheClear(void *);
extern void thStripNodeFree(s32);
extern s32 thModelCacheCount;

void thModelCacheFree(void *arg0) {
    s32 temp_a0;

    temp_a0 = (*(s32 *)((u8 *)(arg0) + 8));
    if (temp_a0 != 0) {
        thStripNodeFree(temp_a0);
    }
    thModelCacheClear(arg0);
    thModelCacheCount -= 1;
}
