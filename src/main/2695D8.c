#include "common.h"

extern void thDrawEntryClear(s32 *);
extern s32 thDrawEntryCount;
extern s32 thOpaqueEntryCount;
extern s32 thTransEntryCount;
extern s32 thModifierEntryCount;
extern s32 thDrawEntries;
extern void thModelCacheClear(s32 *);
extern s32 thModelCacheCount;
extern s32 thModelCache;
extern void thStripNodeClear(s32 *);
extern s32 thModifierVolumeSet;
extern s32 thStripNodeCount;
extern s32 thStripNodeFreeHint;
extern s32 thStripNodeOverflow;
extern s32 thStripNodes;
extern s32 thModifierVolumeNode;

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
