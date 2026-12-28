#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_015E1840[];
extern s32 func_015E0478();

s32 func_015E0000(s32 a0) {
    s32 v4;
    *(s32 *)D_015E1840 = a0;
    M(s32, a0, 0x14) = func_0010F410(32);
    v4 = M(s32, a0, 0x14);
    return func_015E0478;
}
