#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlLightPtr[];
extern u8 D_010599F0[];

void BtlMod105Move80Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    s32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    f32 v40[4];
    s32 v50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    s32 pad70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v80;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x140) > 0) {
        v8 = (v4 + 0x140);
        if (M(f32, v8, 0x24) <= 0.0f) return;
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10[0] = (M(f32, v8, 0x24) - 1.0f);
        v10[1] = v10[2] = v10[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v10));
        njSetTexture(M(s32, v4, 0x8));
        v20 = *(s32 *)btlLightPtr;
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(((M(f32, v20, 0x10) * *(f32 *)v20) / M(f32, M(s32, v4, 0xc), 0x20)), M(f32, v20, 0x8));
        njCalcVector(0, ((*(s32 *)btlLightPtr) + 60), ((u8 *)v30));
        njCnkSetEasyLight(v30[0], v30[1], v30[2]);
        if (M(f32, v8, 0x28) < 0.0f) {
            M(f32, M(s32, v4, 0xc), 0x8) = M(f32, v8, 0x8);
            M(f32, M(s32, v4, 0xc), 0xc) = M(f32, v8, 0xc);
            M(f32, M(s32, v4, 0xc), 0x10) = M(f32, v8, 0x10);
            M(s32, M(s32, v4, 0xc), 0x18) = ((M(s32, v8, 0x14)) - 0x3000);
            M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x24) = M(f32, M(s32, v4, 0xc), 0x28) = M(f32, v8, 0x20);
            njCnkEasyDrawObject(M(s32, v4, 0xc));
        } else {
            M(f32, M(s32, v4, 0x10), 0x8) = M(f32, v8, 0x8);
            M(f32, M(s32, v4, 0x10), 0xc) = M(f32, v8, 0xc);
            M(f32, M(s32, v4, 0x10), 0x10) = M(f32, v8, 0x10);
            M(s32, M(s32, v4, 0x10), 0x18) = ((M(s32, v8, 0x14)) - 0x3000);
            M(f32, M(s32, v4, 0x10), 0x20) = M(f32, M(s32, v4, 0x10), 0x24) = M(f32, M(s32, v4, 0x10), 0x28) = M(f32, v8, 0x20);
            njCnkEasyDrawMotion(M(s32, v4, 0x10), M(s32, v4, 0x14), M(f32, v8, 0x28));
        }
        DrawViewSet(0);
        v40[0] = v40[1] = v40[2] = v40[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v40));
        njControl3D(0x100);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture((v4 + 24));
        njQuadTextureStart(1);
        njSetQuadTexture(0, 0);
        v50 = ((M(s32, a0, 0x118)) + 0x16c);
        v60[0] = v60[1] = 1.0f;
        *(s32 *)&v60[2] = 0;
        *(s32 *)&v60[3] = 0;
        v20 = 0;
        for (; v20 < 0x100; v20 = (v20 + 1), v50 = (v50 + 32)) {
            if (*(s32 *)v50 < 0) continue;
            v80.w = 0xff8264ff;
            v80.sb[3] = ((s32)(M(f32, v8, 0x24) * 255.0f));
            njSetQuadTexture(*(s32 *)v50, v80.w);
            BtlSpriteDraw3d(((u8 *)v60), D_010599F0, M(f32, v50, 0x8), M(f32, v50, 0xc), M(f32, v50, 0x10), 0.0f);
        }
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
}
