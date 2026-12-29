#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01650078();
extern s32 func_016514C0(s32, s32);

s32 func_01650000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = func_0010F410(0x1a0);
    v4 = M(s32, a0, 0x14);
    func_016514C0(v4, a0);
    return func_01650078;
}
