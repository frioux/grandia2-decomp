/* Hardware start-up and shutdown (syHw), and memFree. */
#include "common.h"

typedef struct {
    void *ptr;
    s32 size;
} Block;

extern Block syMallocBlocks[0x400];
extern s32 syMallocUsedSize;
extern s32 syMallocFreeSize;
extern void func_0029A410(void *);

void func_0025EFE8(void) {
}

void func_0025EFF0(void) {
}

void func_0025EFF8(void) {
}

void memFree(void *ptr) {
    s32 i;

    for (i = 0; i < 0x400; i++) {
        if (syMallocBlocks[i].ptr == ptr) {
            syMallocUsedSize -= syMallocBlocks[i].size;
            syMallocFreeSize += syMallocBlocks[i].size;
            syMallocBlocks[i].ptr = 0;
            break;
        }
    }
    func_0029A410(ptr);
}

void syHwFinish(void) {
}

void syHwInit(void) {
}

void syHwInit2(void) {
}
