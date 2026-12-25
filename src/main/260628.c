#include "common.h"

extern u32 *D_00820BA8;
extern s32 D_00820B94;

void func_00260628(u32 *src, s32 n) {
    s32 i;

    D_00820B94 += n;
    for (i = 0; i < n; i++) {
        *D_00820BA8++ = *src++;
    }
}

void func_00260678(u32 *src, s32 n) {
    s32 i;
    s32 j;

    D_00820B94 += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 3; j++) {
            *D_00820BA8++ = *src++;
        }
    }
}

void func_002606D8(u32 *src, s32 n) {
    s32 i;
    s32 j;

    D_00820B94 += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            *D_00820BA8++ = *src++;
        }
    }
}
