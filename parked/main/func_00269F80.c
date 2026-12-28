/* score 1405: the two joining loops are laid out differently. */
#include "common.h"

typedef struct  {
    s32 data;
    s32 size;
    s32 flags;
    s32 spare;
} E;
extern E D_00B322A8[];
extern s32 D_00B37A28;
extern s32 func_00269C20(u32);
extern s32 func_00269C68();
extern void func_00269530(E *);

void func_00269F80(s32 n) {
    E *block = &D_00B322A8[n];
    s32 other;
    block->spare = 0;
    block->flags &= ~5;
    D_00B37A28--;
    while (((other = func_00269C20(block->data + block->size)) != (-1)) && (!(D_00B322A8[other].flags & 1))) {
        block->size += D_00B322A8[other].size;
        func_00269530(&D_00B322A8[other]);
    }
    while ((other = func_00269C68()) != (-1)) {
        if (D_00B322A8[other].flags & 1) {
            if (D_00B322A8[other].flags & 4) {
                if ((D_00B322A8[other].size - D_00B322A8[other].spare) >= 0x200) {
                    block->size += D_00B322A8[other].spare;
                    block->data -= D_00B322A8[other].spare;
                    do {
                        D_00B322A8[other].size -= D_00B322A8[other].spare;
                    }
                    while (0);
                    D_00B322A8[other].spare = 0;
                    D_00B322A8[other].flags &= ~4;
                }
            }
            break;
        }
        D_00B322A8[other].size += block->size;
        func_00269530(block);
        block = &D_00B322A8[other];
    }
}
