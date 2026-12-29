/* score 1405: the two joining loops are laid out differently. */
#include "common.h"

typedef struct  {
    s32 data;
    s32 size;
    s32 flags;
    s32 spare;
} E;
extern E sysHeapNodes[];
extern s32 thHeapUsedCount;
extern s32 thHeapFindBlockAt(u32);
extern s32 thHeapFindBlockBefore();
extern void thHeapNodeClear(E *);

void thHeapFree(s32 n) {
    E *block = &sysHeapNodes[n];
    s32 other;
    block->spare = 0;
    block->flags &= ~5;
    thHeapUsedCount--;
    while (((other = thHeapFindBlockAt(block->data + block->size)) != (-1)) && (!(sysHeapNodes[other].flags & 1))) {
        block->size += sysHeapNodes[other].size;
        thHeapNodeClear(&sysHeapNodes[other]);
    }
    while ((other = thHeapFindBlockBefore()) != (-1)) {
        if (sysHeapNodes[other].flags & 1) {
            if (sysHeapNodes[other].flags & 4) {
                if ((sysHeapNodes[other].size - sysHeapNodes[other].spare) >= 0x200) {
                    block->size += sysHeapNodes[other].spare;
                    block->data -= sysHeapNodes[other].spare;
                    do {
                        sysHeapNodes[other].size -= sysHeapNodes[other].spare;
                    }
                    while (0);
                    sysHeapNodes[other].spare = 0;
                    sysHeapNodes[other].flags &= ~4;
                }
            }
            break;
        }
        sysHeapNodes[other].size += block->size;
        thHeapNodeClear(block);
        block = &sysHeapNodes[other];
    }
}
