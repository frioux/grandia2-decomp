#include "common.h"

/* The VIF packet being built: D_00820BA8 is where the next word goes. */
typedef int u128 __attribute__((mode(TI)));
typedef union {
    u128 q;
    u32 w[4];
} Qword;

extern u32 *D_00820BA8;
extern u32 *D_00820B80;
extern u32 *D_00820B88;
extern u32 *D_00820B8C;
extern s32 D_00820B98;

void func_002609E8(void) {
    D_00820B8C = D_00820B88 = D_00820BA8;
}

void func_00260A08(u32 a, u32 b) {
    u32 *p = D_00820BA8;

    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = b | 0x30000000;
    ((Qword *)p)->w[1] = a;
    p += 4;
    D_00820BA8 = p;
    D_00820B80 = p;
}

void func_00260A40(void) {
    u32 *p = D_00820BA8;

    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = 0x10000000;
    p += 4;
    D_00820B98 = 0;
    D_00820BA8 = p;
}

extern s32 D_00820B98;

s32 func_00260A70(void) {
    s32 ret;

    D_00820B98 = 0;
    return ret;
}
