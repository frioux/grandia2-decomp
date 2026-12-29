#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_015807A0();

s32 func_01580000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = func_0010F410(0x950);
    v4 = M(s32, a0, 0x14);
    func_0010C048(v4, 0x254, 0);
    return func_015807A0;
}
