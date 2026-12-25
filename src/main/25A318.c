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

void func_0025A330(void *d, void *s, s32 n) {
    memcpy(d, s, n << 5);
}

void func_0025A338(void *d, void *s, s32 n) {
    memcpy(d, s, n << 2);
}

void func_0025A340(void *d, void *s, s32 n) {
    memcpy(d, s, n << 3);
}

void func_0025A348(void *d, void *s, s32 n) {
    memcpy(d, s, n << 5);
}
