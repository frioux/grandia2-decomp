#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01441B38();

s32 func_01440000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0x14) = func_0010F410(0x1350);
    v4 = M(s32, a0, 0x14);
    vC = (v4 + 0x350);
    v8 = 0;
    while (v8 < 128) {
        *(s32 *)vC = 0;
        v8 = (v8 + 1);
        vC = (vC + 32);
    }
    return func_01441B38;
}
