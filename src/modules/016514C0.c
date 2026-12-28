#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_016514C0(s32 a0, s32 a1) {
    func_0010C048(a0, 104, 0);
    M(s32, a0, 0xd0) = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a1, 0x18), 0x58)) * 0x254));
}
