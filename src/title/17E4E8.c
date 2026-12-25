#include "common.h"

extern u16 *D_0018BA9C;
extern s32 D_0018BAA4;

void func_0017E4E8(u16 *out, u16 *in) {
    s32 i;

    *out = 0xF030;
    for (i = 0; i < D_0018BAA4 && D_0018BA9C[i] != 0; i++) {
        if (*in == D_0018BA9C[i]) {
            if (i < 0xD0) {
                *out = i + 0x20;
            } else {
                *out = (((i - 0xD0) / 0xD0 + 0xF0) << 8) | (i % 0xD0 + 0x20);
            }
            return;
        }
    }
}
