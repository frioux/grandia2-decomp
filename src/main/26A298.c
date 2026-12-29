#include "common.h"

extern void thStripNodeClear(void *);
extern void thHeapFree(s32);
extern s32 thStripNodeCount;
extern void *thStripNodeFreeHint;

void thStripNodeFree(void *arg0) {
    s32 temp_a0;
    void *temp_a0_2;

    temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x24));
    if (temp_a0 != -1) {
        thHeapFree(temp_a0);
    }
    temp_a0_2 = (*(void **)((u8 *)(arg0) + 0x2C));
    if (temp_a0_2 != 0) {
        thStripNodeFree(temp_a0_2);
    }
    thStripNodeClear(arg0);
    thStripNodeFreeHint = arg0;
    thStripNodeCount -= 1;
}
