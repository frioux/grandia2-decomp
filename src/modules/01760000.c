#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01761038();

s32 func_01760000(s32 a0) {
    M(s32, a0, 0x14) = func_0010F410(0x448);
    return func_01761038;
}
