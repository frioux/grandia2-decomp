#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_016611C0();

s32 func_01660000(s32 a0) {
    M(s32, a0, 0x14) = func_0010F410(0x10d4);
    return func_016611C0;
}
