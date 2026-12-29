#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod107Load(s32 a0) {
    ModelToggleNodeHidden(M(s32, a0, 0x8), 31);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 7);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 26);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 18);
}
