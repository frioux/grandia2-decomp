#include "draw_heap.h"

void func_00269530(s32 *self) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
}

extern s32 D_00B37A28;
extern char D_00855800[];
extern char D_00B37A80[];
extern char *D_00B72400;

void func_00269548(void) {
    s32 i;
    HeapNode *node;

    node = sysHeapNodes;
    for (i = 0; i < 0x578; i++) {
        func_00269530((s32 *)node);
        node++;
    }
    node = sysHeapNodes;
    D_00B37A28 = 0;
    sysHeapNodes[0].data = D_00855800;
    node->kind = 2;
    node->size = 0x2DCAA8;
    node->extra = 0;
    D_00B72400 = D_00B37A80;
}
