/* score 20 (2026-12-30): the size parameter is reassigned (not a separate total) so it stays in $s0 as the
 * disc does; the permuter's dead i-assignment in the gap expression and the do/while wrapper rotate the
 * loop temporaries. What remains: in the first loop the address add writes $v0 for the block pointer where
 * the disc reuses $a3, and the last loop's loaded block size is in $t0 instead of $v1. */
#include "common.h"

typedef struct {
    u32 data;
    s32 size;
} Block;
#define T u32

extern Block syMallocBlocks[];
extern s32 syMallocUsedSize;
extern s32 syMallocFreeSize;
extern T malloc(s32);
extern void scePrintf(const char *, ...);

/* Allocate from the heap and remember the block; on failure print the heap and stop. */
void *memAlloc(s32 size) {
    T data;
    s32 i;

    data = malloc(size);
    if (data != 0) {
  do { for (i = 0; i < 0x400; i++) { if (syMallocBlocks[i].data == 0) { size = (size & 0xFFFFFFF0U) + 0x10; syMallocUsedSize += size; syMallocFreeSize -= size; syMallocBlocks[i].data = data; syMallocBlocks[i].size = size; break; } } } while (0);
        if (i >= 0x400) {
            scePrintf(STR_003FD498);
        }
    } else {
        s32 total = 0;
        s32 next = 0x400;
        T prev = 0;

        scePrintf(STR_003FD4C0, size, syMallocUsedSize, syMallocFreeSize);
        while (1) {
            s32 last;
            T lowest;
            u32 gap;

            last = next;
            next = 0x400;
            lowest = (T) 0xFFFFFFFF;
            for (i = 0; i < 0x400; i++) {
                if (syMallocBlocks[i].data != 0 && syMallocBlocks[i].data < lowest && prev < syMallocBlocks[i].data) {
                    lowest = syMallocBlocks[i].data;
                    next = i;
                }
            }
            if (next == 0x400) {
                break;
            }
            scePrintf(STR_003FD4E8, syMallocBlocks[next].data, syMallocBlocks[next].size,
                      last != 0x400 ? lowest - prev - (i = syMallocBlocks[last].size) : lowest - prev, total);
            total += syMallocBlocks[next].size;
            prev = lowest;
        }
        for (;;) {
        }
    }
    return (void *) data;
}
