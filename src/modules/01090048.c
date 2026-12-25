#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern s32 func_01090100();

void func_01090048(s32 a0, s32 a1) {
    if (a1 != 165) {
    } else {
        if (M(s32, a0, 0x74)) {
        } else {
            M(s32, a0, 0xe8) = func_01090100;
            goto L32;
        }
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
        goto L32;
        L32:;
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
