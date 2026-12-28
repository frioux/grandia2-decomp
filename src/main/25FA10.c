#include "common.h"

typedef struct {
    u64 data;
    u64 reg;
} A;

void func_0025FA10(A **p) {
    A *q = *p;

    q->data = ((u64)0x10000000 << 32) | 0x8000;
    q->reg = 0xE;
    q++;
    *p = q;
}

extern volatile s32 D_0040FF60;
extern volatile s32 D_0040FF64;
extern volatile s32 D_0040FF68;
extern volatile s32 D_002E70C8;
extern s32 D_002E70CC;
extern s32 D_002E70D4;
extern u8 gsDoubleBuffer[];
extern u8 gsDoubleBuffer2[];

s32 SleepThread(void);
s32 func_00260F98(s32, s32);
void func_00285A20(void *, s32);
s32 func_00260D00(void);

/* the thread that swaps the display buffers */
void func_0025FA38(void) {
    for (;;) {
        s32 i;
        SleepThread();
        D_0040FF68 = D_002E70D4 & 1;
        if (func_00260F98(1, 0)) {
            D_0040FF64 = 0;
            while (func_00260F98(1, 0)) {
                while (D_0040FF64 == 0) {
                    for (i = 0; (i < 10) && (D_0040FF64 == 0); i++) {
                    }
                }
            }
        }
        if (D_002E70C8) {
            func_00285A20(gsDoubleBuffer, 0);
            func_00285A20(gsDoubleBuffer2, 0);
        } else {
            func_00285A20(gsDoubleBuffer, D_0040FF68);
        }
        func_00260D00();
        D_002E70CC = D_002E70D4;
    }
}

/* the vblank handler that wakes it */
s32 func_0025FB68(void) {
    D_0040FF60++;
    D_0040FF64++;
    asm volatile("sync; ei");
    return 0;
}
