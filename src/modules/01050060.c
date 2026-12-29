#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01050060(s32 a0) {
    ModelToggleNodeHidden(M(s32, a0, 0x8), 48);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 30);
}
