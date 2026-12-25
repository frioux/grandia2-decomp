#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern u32 * volatile D_00820BA8;
extern u32 * volatile D_00820B80;
extern void func_00260428(void);

void func_00260738(void) {
    volatile u32 *start, *p;

    func_00260428();
    p = D_00820BA8;
    start = D_00820B80;
    *start = (((s32)((u8 *)p - (u8 *)start) >> 4) - 1) | 0x10000000;
    D_00820B80 = p;
    *(volatile u128 *)p = 0;
    p[0] = 0x10000000;
    D_00820BA8 = p + 4;
}
