#include "common.h"

extern void *memcpy(void *, const void *, u32);

void njMemCopy(void *d, void *s, u32 n) {
    memcpy(d, s, n);
}

void njMemCopy16(void *d, void *s, s32 n) {
    memcpy(d, s, n << 4);
}

void njMemCopy2(void *d, void *s, s32 n) {
    memcpy(d, s, n << 1);
}

void njMemCopy32(void *d, void *s, s32 n) {
    memcpy(d, s, n << 5);
}

void njMemCopy4(void *d, void *s, s32 n) {
    memcpy(d, s, n << 2);
}

void njMemCopy8(void *d, void *s, s32 n) {
    memcpy(d, s, n << 3);
}

void func_0025A348(void *d, void *s, s32 n) {
    memcpy(d, s, n << 5);
}
