#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

s32 func_01583638(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    s32 v10;
    s32 v14;
    v14 = 0;
    vC = a1;
    v10 = (a1 + (a2 * 16));
    while (((u32)vC < v10)) {
        (*(s32 *)vC)++;
        if (((*(s32 *)vC >= 0) && (*(s32 *)vC < M(s32, a0, 0x88)))) {
            v14 = (v14 + 1);
        }
        vC = (vC + 16);
    }
    return v14;
}
