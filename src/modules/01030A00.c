#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlPhasePtr[];
extern u8 btlFxTexListPtr[];
extern u8 D_01045CE0[];
extern u8 D_01045D00[];
extern s32 func_01045B30(f32);

void BtlMod103Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    s32 v28;
    s32 v2C;
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    v4 = M(s32, a0, 0x120);
    if (M(f32, a0, 0xc) <= 0.0f) return;
    v8 = ((M(s32, a0, 0x11c)) + 0x220);
    vC = 0;
    for (; vC < 4; vC = (vC + 1), v8 = (v8 + 64)) {
        if (*(s32 *)v8 > 0) {
            if (M(f32, v8, 0x4) < 1.0f) {
                if (M(f32, v8, 0x4) <= 0.0f) continue;
                njControl3D(0x920);
                njSetConstantAttr(0xffffffff, 0x800);
                v10 = ((M(f32, v8, 0x4) * M(f32, a0, 0xc)) - 1.0f);
                v14 = v18 = v1C = 0.0f;
                njSetConstantMaterial(((u8 *)&v10));
            }
            M(f32, M(s32, v4, 0x34), 0x8) = M(f32, v8, 0xc);
            M(f32, M(s32, v4, 0x34), 0xc) = M(f32, v8, 0x10);
            M(f32, M(s32, v4, 0x34), 0x10) = M(f32, v8, 0x14);
            M(s32, M(s32, v4, 0x34), 0x14) = M(s32, v8, 0x28);
            M(s32, M(s32, v4, 0x34), 0x18) = M(s32, v8, 0x24);
            if (M(s32, v8, 0x34) == 134) {
                M(f32, M(s32, v4, 0x34), 0x20) = M(f32, M(s32, v4, 0x34), 0x24) = M(f32, M(s32, v4, 0x34), 0x28) = 1.5f;
                njCnkEasyDrawObject(M(s32, v4, 0x34));
                M(f32, M(s32, v4, 0x34), 0x20) = M(f32, M(s32, v4, 0x34), 0x24) = M(f32, M(s32, v4, 0x34), 0x28) = 1.0f;
            } else {
                njCnkEasyDrawObject(M(s32, v4, 0x34));
            }
            v10 = v14 = v18 = v1C = 1.0f;
            njSetConstantMaterial(((u8 *)&v10));
            njControl3D(0x100);
        }
    }
    switch ((*(s32 *)(*(s32 *)btlPhasePtr) < 128)) {
    case 0:
        njFogDisable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture(*(s32 *)btlFxTexListPtr);
        njQuadTextureStart(1);
        njSetQuadTexture(0, 0);
        v2C = 0;
        v8 = ((M(s32, a0, 0x11c)) + 0x1c0);
        vC = 0;
        for (; vC < 4; vC = (vC + 1), v8 = (v8 + 24)) {
            if (*(f32 *)v8 <= 0.0f) continue;
            njSetQuadTexture(18, (((func_01045B30(((*(f32 *)v8 * 4.27819e+09f) * M(f32, a0, 0xc)))) & (-0x1000000)) + 0xffffff));
            v28 = M(s32, v8, 0x4);
            v20 = v24 = M(f32, v8, 0x8);
            BtlSpriteDraw3d(((u8 *)&v20), D_01045CE0, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14), 0.0f);
        }
        v28 = 0;
        njSetQuadTexture(19, (((func_01045B30((M(f32, a0, 0xc) * 4.27819e+09f))) & (-0x1000000)) + 0xffffff));
        v8 = M(s32, a0, 0x11c);
        vC = 0;
        for (; vC < 16; vC = (vC + 1), v8 = (v8 + 28)) {
            if (*(f32 *)v8 <= 0.0f) continue;
            v20 = v24 = *(f32 *)v8;
            BtlSpriteDraw3d(((u8 *)&v20), D_01045D00, M(f32, v8, 0x4), M(f32, v8, 0x8), M(f32, v8, 0xc), 0.0f);
        }
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
