/* The renderer: clearing its pools. */
#include "common.h"
#include "draw_heap.h"

extern s32 thHeapUsedCount;
extern char thHeapArea[];
extern char thPolyPool[];
extern char *thPolyPoolPtr;
extern s32 thDrawEntryCount;
extern s32 thOpaqueEntryCount;
extern s32 thTransEntryCount;
extern s32 thModifierEntryCount;
extern s32 thDrawEntries;
extern s32 thModelCacheCount;
extern s32 thModelCache;
extern s32 thModifierVolumeSet;
extern s32 thStripNodeCount;
extern s32 thStripNodeFreeHint;
extern s32 thStripNodeOverflow;
extern s32 thStripNodes;
extern s32 thModifierVolumeNode;

void thModelCacheClear(s32 *self) {
    self[0] = 0;
    self[2] = 0;
    self[1] = 0;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0;
}

void thDrawEntryClear(s32 *self) {
    self[0] = 0;
    self[26] = 0;
}

void thStripNodeClear(s32 *self) {
    self[12] = 0;
    self[6] = 0;
    self[11] = 0;
    self[9] = -1;
}

void thHeapNodeClear(s32 *self) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
}

void thHeapInit(void) {
    s32 i;
    HeapNode *node;

    node = sysHeapNodes;
    for (i = 0; i < 0x578; i++) {
        thHeapNodeClear((s32 *)node);
        node++;
    }
    node = sysHeapNodes;
    thHeapUsedCount = 0;
    sysHeapNodes[0].data = thHeapArea;
    node->kind = 2;
    node->size = 0x2DCAA8;
    node->extra = 0;
    thPolyPoolPtr = thPolyPool;
}

void thDrawEntryInit(void) {
    s32 *var_s1;
    s32 var_s0;

    var_s1 = &thDrawEntries;
    thDrawEntryCount = 0;
    var_s0 = 0x63F;
    thOpaqueEntryCount = 0;
    thTransEntryCount = 0;
    thModifierEntryCount = 0;
    do {
        var_s0 -= 1;
        thDrawEntryClear(var_s1);
        var_s1 += 27;
    } while (var_s0 >= 0);
}

void thModelCacheInit(void) {
    s32 *var_s1;
    s32 var_s0;

    var_s1 = &thModelCache;
    var_s0 = 0x1F3;
    thModelCacheCount = 0;
    do {
        var_s0 -= 1;
        thModelCacheClear(var_s1);
        var_s1 += 6;
    } while (var_s0 >= 0);
}

void thStripNodeInit(void) {
    s32 *var_s1;
    s32 var_s0;

    thStripNodeCount = 0;
    var_s1 = &thStripNodes;
    var_s0 = 0x707;
    thStripNodeFreeHint = 0;
    thStripNodeOverflow = 0;
    do {
        var_s0 -= 1;
        thStripNodeClear(var_s1);
        var_s1 += 13;
    } while (var_s0 >= 0);
    thModifierVolumeSet = 0;
    thStripNodeClear(&thModifierVolumeNode);
}
