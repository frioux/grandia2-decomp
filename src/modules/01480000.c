#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01480F08();

s32 func_01480000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = func_0010F410(0x1a34);
    v4 = M(s32, a0, 0x14);
    if (*(s32 *)(M(s32, a0, 0x18)) >= 4) {
        M(s32, v4, 0x1a30) = *(s32 *)(M(s32, M(s32, a0, 0x18), 0x120));
    } else {
        M(s32, v4, 0x1a30) = 0;
    }
    return func_01480F08;
}
