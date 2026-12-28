/* score 1405: the two joining loops are laid out differently. */
#include "common.h"

typedef struct  {
    s32 data;
    s32 size;
    s32 flags;
    s32 spare;
} E;
extern E sysHeapNodes[];
extern s32 D_00B37A28;
extern s32 func_00269C20(u32);
extern s32 func_00269C68();
extern void func_00269530(E *);

void func_00269F80(s32 n) {
    E *block = &sysHeapNodes[n];
    s32 other;
    block->spare = 0;
    block->flags &= ~5;
    D_00B37A28--;
    while (((other = func_00269C20(block->data + block->size)) != (-1)) && (!(sysHeapNodes[other].flags & 1))) {
        block->size += sysHeapNodes[other].size;
        func_00269530(&sysHeapNodes[other]);
    }
    while ((other = func_00269C68()) != (-1)) {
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
        func_00269530(block);
        block = &sysHeapNodes[other];
    }
}
