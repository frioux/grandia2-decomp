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

s32 func_002790E0(S *s) {
    WaitSema(s->sema);
    s->busy = 0;
    REG(0x1000F590) = 0x10000;
    __asm__ volatile("");
    func_00278A68(5);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    s->r[0] = REG(0x1000B410);
    s->r[1] = REG(0x1000B430);
    s->r[2] = REG(0x1000B420);
    s->r[3] = REG(0x1000B400);
    while (REG(0x10002010) & 0xF0) {
    }
    REG(0x1000F590) = 0x10000;
    __asm__ volatile("");
    func_00278A10(0);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    s->r[4] = REG(0x1000B010);
    s->r[5] = REG(0x1000B020);
    s->r[6] = REG(0x1000B000);
    s->r[7] = REG(0x10002020);
    s->r[8] = REG(0x10002010);
    SignalSema(s->sema);
    return 1;
}
