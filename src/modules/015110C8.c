#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01511B28(s32);
extern s32 func_015121E0(s32);
extern s32 func_015131B0(s32);

void func_015110C8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njSetTexture((v4 + 168));
    njQuadTextureStart(1);
    func_01511B28(v4);
    func_015121E0(v4);
    njQuadTextureEnd();
    if (!M(s32, v4, 0x14)) {
        func_015131B0(v4);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
