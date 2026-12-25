#include "common.h"

extern void WaitSema(s32), SignalSema(s32), DeleteSema(s32);
extern void func_00278A68(s32), func_00278A10(s32);
typedef struct {
    s32 unk0[7];
    s32 r[9];
    s32 sema;
    s32 busy;
} S;
#define REG(a) (*(volatile u32 *)(a))

s32 func_00279568(S *s) {
    REG(0x1000F590) = 0x10000;
    __asm__ volatile("");
    func_00278A68(5);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    REG(0x1000B420) = 0;
    REG(0x1000B410) = 0;
    REG(0x1000B430) = 0;
    DeleteSema(s->sema);
    return 1;
}
