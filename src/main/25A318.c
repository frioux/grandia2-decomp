#include "common.h"

extern void *memcpy(void *, const void *, u32);

void func_0025A318(void *d, void *s, u32 n) {
    memcpy(d, s, n);
}

void func_0025A320(void *d, void *s, s32 n) {
    memcpy(d, s, n << 4);
}

void func_0025A328(void *d, void *s, s32 n) {
    memcpy(d, s, n << 1);
}
