#include "common.h"

extern void syRtcReadClock(void);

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

extern s32 fptoui(f32);

s32 syTmrCountToMicro(u32 n) {
    return fptoui(n * 1.7066667f);
}
