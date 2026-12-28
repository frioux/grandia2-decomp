#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01551010(s32);

void func_01550948(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    njFogDisable();
    njSetTexture((v4 + 0x31c));
    func_01551010(v4);
    njFogEnable();
}
