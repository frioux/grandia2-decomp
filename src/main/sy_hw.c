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
extern void *malloc(s32);
extern void scePrintf(const char *, ...);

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

/* Allocate from the heap and remember the block; on failure print the heap and stop. */
void *memAlloc(s32 size) {
    void *data;
    s32 i;

    data = malloc(size);
    if (data != 0) {
        for (i = 0; i < 0x400; i++) {
            if (syMallocBlocks[i].ptr == 0) {
                size = (size & 0xFFFFFFF0U) + 0x10;
                syMallocUsedSize += size;
                syMallocBlocks[i].ptr = data;
                syMallocBlocks[i].size = size;
                syMallocFreeSize -= size;
                break;
            }
        }
        if (i >= 0x400) {
            scePrintf(STR_003FD498);
        }
    } else {
        s32 total = 0;
        s32 next = 0x400;
        u32 prev = 0;

        scePrintf(STR_003FD4C0, size, syMallocUsedSize, syMallocFreeSize);
        while (1) {
            s32 last;
            u32 lowest;

            last = next;
            next = 0x400;
            lowest = 0xFFFFFFFF;
            for (i = 0; i < 0x400; i++) {
                if (syMallocBlocks[i].ptr != 0 && (u32)syMallocBlocks[i].ptr < lowest && prev < (u32)syMallocBlocks[i].ptr) {
                    lowest = (u32)syMallocBlocks[i].ptr;
                    next = i;
                }
            }
            if (next == 0x400) {
                break;
            }
            scePrintf(STR_003FD4E8, syMallocBlocks[next].ptr, syMallocBlocks[next].size,
                      last != 0x400 ? lowest - prev - syMallocBlocks[last].size : lowest - prev, total);
            total += syMallocBlocks[next].size;
            prev = lowest;
        }
        for (;;) {
        }
    }
    return data;
}
