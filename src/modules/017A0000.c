#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_017A0068();

s32 func_017A0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = func_0010F410(4);
    v4 = M(s32, a0, 0x14);
    return func_017A0068;
}
