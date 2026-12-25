/* score 170: register choice for the next write position */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));
typedef union {
    u128 q;
    u32 w[4];
} Qword;
extern u32 *D_00820BA8;
extern u32 *D_00820B80;
extern void func_00260428(void);

void func_00260738(void) {
    u32 *start, *p;

    func_00260428();
    start = D_00820B80;
    p = D_00820BA8;
    ((Qword *)start)->w[0] = (((s32)((u8 *)p - (u8 *)start) >> 4) - 1) | 0x10000000;
    D_00820B80 = p;
    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = 0x10000000;
    p += 4;
    D_00820BA8 = p;
}
