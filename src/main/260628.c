#include "common.h"

extern u32 *gsPacketPtr;
extern s32 D_00820B94;

void func_00260628(u32 *src, s32 n) {
    s32 i;

    D_00820B94 += n;
    for (i = 0; i < n; i++) {
        *gsPacketPtr++ = *src++;
    }
}

void func_00260678(u32 *src, s32 n) {
    s32 i;
    s32 j;

    D_00820B94 += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 3; j++) {
            *gsPacketPtr++ = *src++;
        }
    }
}

void func_002606D8(u32 *src, s32 n) {
    s32 i;
    s32 j;

    D_00820B94 += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            *gsPacketPtr++ = *src++;
        }
    }
}

typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {
    u128 q;
    u32 w[4];
} Qword;

extern Qword *D_00820B80;
extern void func_00260428(void);

void func_00260738(void) {
    Qword *p;
    Qword *start;

    func_00260428();
    start = D_00820B80;
    p = (Qword *) gsPacketPtr;
    start->w[0] = ((((u8 *) p - (u8 *) start) >> 4) - 1) | 0x10000000;
    D_00820B80 = p;
    p->q = 0;
    start = p + 1;
    p->w[0] = 0x10000000;
    gsPacketPtr = (u32 *) start;
}
