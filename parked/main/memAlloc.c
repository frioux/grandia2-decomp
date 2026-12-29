/* score 977: the disc keeps fewer saved registers in the walk over the heap. */
#include "common.h"

typedef struct {
    u32 data;
    s32 size;
} Block;

extern Block syMallocBlocks[];
extern s32 syMallocUsedSize;
extern s32 syMallocFreeSize;
extern u32 func_0029A3E8(s32);
extern s32 scePrintf(const char *, ...);

/* Allocate from the heap and remember the block; on failure print the heap and stop. */
void *memAlloc(s32 size) {
    u32 data;
    s32 i;

    data = func_0029A3E8(size);
    if (data != 0) {
        for (i = 0; i < 0x400; i++) {
            if (syMallocBlocks[i].data == 0) {
                size = (size & 0xFFFFFFF0U) + 0x10;
                syMallocUsedSize += size;
                syMallocFreeSize -= size;
                syMallocBlocks[i].data = data;
                syMallocBlocks[i].size = size;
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
            s32 last = next;
            u32 lowest = 0xFFFFFFFF;

            next = 0x400;
            for (i = 0; i < 0x400; i++) {
                if (syMallocBlocks[i].data != 0 && syMallocBlocks[i].data < lowest && prev < syMallocBlocks[i].data) {
                    lowest = syMallocBlocks[i].data;
                    next = i;
                }
            }
            if (next == 0x400) {
                break;
            }
            {
                s32 *size_ = &syMallocBlocks[next].size;
                u32 gap = lowest - prev;

                if (last != 0x400) {
                    gap -= syMallocBlocks[last].size;
                }
                scePrintf(STR_003FD4E8, syMallocBlocks[next].data, *size_, gap, total);
                prev = lowest;
                total += *size_;
            }
        }
        for (;;) {
        }
    }
    return (void *) data;
}
