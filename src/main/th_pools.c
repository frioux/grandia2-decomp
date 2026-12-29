/* The renderer: clearing its pools. */
#include "draw_heap.h"
#include "th_render.h"

extern s32 thHeapUsedCount;
extern char thHeapArea[];
extern char thPolyPool[];
extern char *thPolyPoolPtr;
extern s32 thDrawEntryCount;
extern s32 thOpaqueEntryCount;
extern s32 thTransEntryCount;
extern s32 thModifierEntryCount;
extern ThDrawEntry thDrawEntries[0x640];
extern s32 thModelCacheCount;
extern ThModelCache thModelCache[500];
extern s32 thModifierVolumeSet;
extern s32 thStripNodeCount;
extern ThStripNode *thStripNodeFreeHint;
extern s32 thStripNodeOverflow;
extern ThStripNode thStripNodes[0x708];
extern ThStripNode thModifierVolumeNode;

void thModelCacheClear(ThModelCache *cache) {
    cache->model = 0;
    cache->nodes = 0;
    cache->nodeCount = 0;
    cache->flags = 0;
    cache->draws = 0;
    cache->age = 0;
}

void thDrawEntryClear(ThDrawEntry *entry) {
    entry->flags = 0;
    entry->node = 0;
}

void thStripNodeClear(ThStripNode *node) {
    node->data = 0;
    node->flags = 0;
    node->next = 0;
    node->heapBlock = -1;
}

void thHeapNodeClear(HeapNode *node) {
    node->data = 0;
    node->size = 0;
    node->kind = 0;
    node->extra = 0;
}

/* Empty the heap: one free block covering all of it. */
void thHeapInit(void) {
    s32 i;
    HeapNode *node = sysHeapNodes;

    for (i = 0; i < 0x578; i++, node++) {
        thHeapNodeClear(node);
    }
    node = sysHeapNodes;
    thHeapUsedCount = 0;
    node->data = thHeapArea;
    node->kind = 2;
    node->size = 0x2DCAA8;
    node->extra = 0;
    thPolyPoolPtr = thPolyPool;
}

void thDrawEntryInit(void) {
    ThDrawEntry *entry = thDrawEntries;
    s32 i;

    thDrawEntryCount = 0;
    thOpaqueEntryCount = 0;
    thTransEntryCount = 0;
    thModifierEntryCount = 0;
    for (i = 0; i < 0x640; i++, entry++) {
        thDrawEntryClear(entry);
    }
}

void thModelCacheInit(void) {
    ThModelCache *cache = thModelCache;
    s32 i;

    thModelCacheCount = 0;
    for (i = 0; i < 500; i++, cache++) {
        thModelCacheClear(cache);
    }
}

void thStripNodeInit(void) {
    ThStripNode *node;
    s32 i;

    thStripNodeCount = 0;
    node = thStripNodes;
    thStripNodeFreeHint = 0;
    thStripNodeOverflow = 0;
    for (i = 0; i < 0x708; i++, node++) {
        thStripNodeClear(node);
    }
    thModifierVolumeSet = 0;
    thStripNodeClear(&thModifierVolumeNode);
}
