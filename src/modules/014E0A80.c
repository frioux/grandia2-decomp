#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_014E14B8(s32);
extern s32 func_014E1B50(s32);

void func_014E0A80(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njSetTexture((v4 + 148));
    njQuadTextureStart(1);
    func_014E14B8(v4);
    func_014E1B50(v4);
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
