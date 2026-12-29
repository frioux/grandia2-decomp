/* Timers (syTmr). */
#include "common.h"

extern void syRtcReadClock(void);
extern s32 fptoui(f32);

void func_0025F508(void) {
}

void syRtcInit(void) {
    syRtcReadClock();
}

void func_0025F518(void) {
}

void func_0025F520(void) {
}

void func_0025F528(void) {
}

void func_0025F530(void) {
}

void func_0025F538(void) {
}

void func_0025F540(void) {
}

s32 syTmrCountToMicro(u32 n) {
    return fptoui(n * 1.7066667f);
}

s32 syTmrDiffCount(s32 arg0, s32 arg1) {
    return arg1 - arg0;
}

void func_0025F5A8(void) {
}

void func_0025F5B0(void) {
}

void func_0025F5B8(void) {
}

void func_0025F5C0(void) {
}

void func_0025F5C8(void) {
}

void func_0025F5D0(void) {
}

void func_0025F5D8(void) {
}

void func_0025F5E0(void) {
}

void func_0025F5E8(void) {
}

void func_0025F5F0(void) {
}

u32 syTmrGetCount(void) {
    return *(volatile u32 *)0x10000000;
}
