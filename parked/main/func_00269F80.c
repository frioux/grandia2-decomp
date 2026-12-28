/* score 1405: the two joining loops are laid out differently. */
#include "common.h"

typedef struct  {
    s32 data;
    s32 size;
    s32 flags;
    s32 spare;
} E;
extern E btlUnits[];
extern s32 D_00B37A28;
extern s32 func_00269C20(u32);
extern s32 func_00269C68();
extern void func_00269530(E *);

void func_00269F80(s32 n) {
    E *block = &btlUnits[n];
    s32 other;
    block->spare = 0;
    block->flags &= ~5;
    D_00B37A28--;
    while (((other = func_00269C20(block->data + block->size)) != (-1)) && (!(btlUnits[other].flags & 1))) {
        block->size += btlUnits[other].size;
        func_00269530(&btlUnits[other]);
    }
    while ((other = func_00269C68()) != (-1)) {
        if (btlUnits[other].flags & 1) {
            if (btlUnits[other].flags & 4) {
                if ((btlUnits[other].size - btlUnits[other].spare) >= 0x200) {
                    block->size += btlUnits[other].spare;
                    block->data -= btlUnits[other].spare;
                    do {
                        btlUnits[other].size -= btlUnits[other].spare;
                    }
                    while (0);
                    btlUnits[other].spare = 0;
                    btlUnits[other].flags &= ~4;
                }
            }
            break;
        }
        btlUnits[other].size += block->size;
        func_00269530(block);
        block = &btlUnits[other];
    }
}
