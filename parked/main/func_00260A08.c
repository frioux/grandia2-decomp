#include "common.h"

typedef unsigned int u128_ __attribute__((mode(TI)));
extern u32 *D_00820BA8, *D_00820B80;

void func_00260A08(u32 a, u32 b) {
    u32 *p = D_00820BA8;

    *(u128_ *)p = 0;
    p[0] = b | 0x30000000;
    p[1] = a;
    D_00820B80 = D_00820BA8 = p + 4;
}

