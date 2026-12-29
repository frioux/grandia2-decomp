#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01070068(s32 a0) {
    func_0010D790(M(s32, a0, 0x8), 31);
    func_0010D790(M(s32, a0, 0x8), 7);
    func_0010D790(M(s32, a0, 0x8), 26);
    func_0010D790(M(s32, a0, 0x8), 18);
}
