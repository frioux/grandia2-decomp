#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01550398();

s32 func_01550000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0x14) = func_0010F410(0x324);
    v4 = M(s32, a0, 0x14);
    vC = (v4 + 4);
    v8 = 0;
    while (v8 < 12) {
        *(s32 *)vC = 0;
        v8 = (v8 + 1);
        vC = (vC + 64);
    }
    return func_01550398;
}
