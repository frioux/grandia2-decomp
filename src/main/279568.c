#include "common.h"

extern void WaitSema(s32), SignalSema(s32), DeleteSema(s32);
extern void setD4Chcr(s32), setD3Chcr(s32);
typedef struct {
    s32 unk0[7];
    s32 r[9];
    s32 sema;
    s32 busy;
} S;
#define REG(a) (*(volatile u32 *)(a))

s32 viBufDelete(S *s) {
    REG(0x1000F590) = 0x10000;
    setD4Chcr(5);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    REG(0x1000B420) = 0;
    REG(0x1000B410) = 0;
    REG(0x1000B430) = 0;
    DeleteSema(s->sema);
    return 1;
}
