#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod182DrawPost(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x120);
    njSetTexture(M(s32, M(s32, v4, 0x24), 0x4));
    v8 = M(s32, a0, 0x11c);
    vC = 0;
    for (; vC < 4; vC = (vC + 1), v8 = (v8 + 68)) {
        if (*(s32 *)v8 > 0) {
            if (M(f32, v8, 0x4) < 1.0f) {
                if (M(f32, v8, 0x4) <= 0.0f) continue;
                njControl3D(0x920);
                njSetConstantAttr(0xffffffff, 0x800);
                v10 = (M(f32, v8, 0x4) - 1.0f);
                v14 = v18 = v1C = 0.0f;
                njSetConstantMaterial(((u8 *)&v10));
            }
            M(f32, *(s32 *)(M(s32, v4, 0x24)), 0x8) = M(f32, v8, 0xc);
            M(f32, *(s32 *)(M(s32, v4, 0x24)), 0xc) = M(f32, v8, 0x10);
            M(f32, *(s32 *)(M(s32, v4, 0x24)), 0x10) = M(f32, v8, 0x14);
            M(s32, *(s32 *)(M(s32, v4, 0x24)), 0x14) = M(s32, v8, 0x28);
            M(s32, *(s32 *)(M(s32, v4, 0x24)), 0x18) = M(s32, v8, 0x24);
            njCnkEasyDrawObject(*(s32 *)(M(s32, v4, 0x24)));
            v10 = v14 = v18 = v1C = 1.0f;
            njSetConstantMaterial(((u8 *)&v10));
            njControl3D(0x100);
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njSetTexture(M(s32, a0, 0x24));
}
