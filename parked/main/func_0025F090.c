/* score 1097: the disc keeps one fewer saved register in the walk over the heap. */
#include "common.h"

typedef struct {
    u32 data;
    s32 size;
} Block;

extern Block D_0040DAD0[];
extern s32 D_002E6AFC;
extern s32 D_002E6B00;
extern u32 func_0029A3E8(s32);
extern s32 scePrintf(const char *, ...);

/* Allocate from the heap and remember the block; on failure print the heap and stop. */
void *func_0025F090(s32 size) {
    u32 data;
    s32 i;

    data = func_0029A3E8(size);
    if (data != 0) {
        for (i = 0; i < 0x400; i++) {
            if (D_0040DAD0[i].data == 0) {
                size = (size & 0xFFFFFFF0U) + 0x10;
                D_002E6AFC += size;
                D_002E6B00 -= size;
                D_0040DAD0[i].data = data;
                D_0040DAD0[i].size = size;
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

        scePrintf(STR_003FD4C0, size, D_002E6AFC, D_002E6B00);
        while (1) {
            s32 last = next;
            u32 lowest = 0xFFFFFFFF;

            next = 0x400;
            for (i = 0; i < 0x400; i++) {
                if (D_0040DAD0[i].data != 0 && D_0040DAD0[i].data < lowest && prev < D_0040DAD0[i].data) {
                    lowest = D_0040DAD0[i].data;
                    next = i;
                }
            }
            if (next == 0x400) {
                break;
            }
            {
                Block *block = &D_0040DAD0[next];
                u32 gap = lowest - prev;

                if (last != 0x400) {
                    gap -= D_0040DAD0[last].size;
                }
                scePrintf(STR_003FD4E8, block->data, block->size, gap, total);
                prev = lowest;
                total += block->size;
            }
        }
        for (;;) {
        }
    }
    return (void *) data;
}
