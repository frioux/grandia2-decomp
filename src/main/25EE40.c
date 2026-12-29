#include "common.h"

extern void FlushCache(s32);

s32 sysBiosFontLock(void) {
    return 0;
}

void sysBiosFontUnlock(void) {
}

s32 sysBiosFontGetData(void) {
    return 0;
}

s32 sysBiosFontGetCharOffset(void) {
    return 0;
}

void sysBiosFontGetCharSize(void) {
}

s32 func_0025EE68(void) {
    return 0;
}

void func_0025EE70(void) {
}

void func_0025EE78(void) {
}

void func_0025EE80(void) {
}

void func_0025EE88(void) {
}

void syCacheInvalidateData(void) {
    FlushCache(1);
}

void func_0025EE98(void) {
}

void func_0025EEA0(void) {
}

extern void SyncDCache(u8 *, u8 *);
void syCacheWriteBackRange(u8 *p, s32 n) {
    SyncDCache(p, p + n);
}
