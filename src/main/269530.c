#include "draw_heap.h"

void thHeapNodeClear(s32 *self) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
}

extern s32 thHeapUsedCount;
extern char thHeapArea[];
extern char thPolyPool[];
extern char *thPolyPoolPtr;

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
