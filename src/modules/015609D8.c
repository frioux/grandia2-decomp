#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_015616D0(s32);

void func_015609D8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    njFogDisable();
    njSetTexture((v4 + 0x350));
    func_015616D0(v4);
    njFogEnable();
}
