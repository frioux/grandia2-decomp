#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_019A0058(s32 a0) {
    ModelToggleNodeHidden(M(s32, a0, 0x8), 207);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 208);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 227);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 233);
}
