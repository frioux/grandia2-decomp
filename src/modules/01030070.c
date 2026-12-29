#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01030070(s32 a0) {
    func_0010D790(M(s32, a0, 0x8), 15);
    func_0010D790(M(s32, a0, 0x8), 29);
}
