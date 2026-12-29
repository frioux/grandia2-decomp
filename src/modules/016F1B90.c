#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_016F1B90(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20[4];
    f32 v30;
    s32 v34;
    s32 v38;
    s32 v3C;
    f32 v40[4];
    s32 v50;
    s32 v54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    v4 = M(s32, a0, 0x14);
    njFogDisable();
    njControl3D(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njSetTexture((v4 + 44));
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    v8 = (v4 + 52);
    vC = (s32)((u8 *)&((struct { u8 pad[52]; struct { u8 b[0xc8c]; } e[1]; } *)v4)->e[M(s32, v4, 0x96f4)]);
    while ((u32)v8 < vC) {
        if (0.0f < M(f32, v8, 0x28)) {
            M(s32, v8, 0x40) = M(s32, v8, 0x58) = M(s32, v8, 0x70) = M(s32, v8, 0x88) = (((u32)(M(f32, v8, 0x28) * 255.0f)) * 0x1010101);
            njDrawTexture3DExSetData((v8 + 44), 4);
        }
        v8 = (v8 + 0xc8c);
    }
    njDrawTexture3DExEnd();
    njControl3D(0x8800);
    njSetConstantAttr(0xffffffff, 0x1900);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v10[0] = 0;
    *(s32 *)&v10[1] = 0;
    *(s32 *)&v10[2] = 0;
    *(s32 *)&v10[3] = 0;
    njSetTexture((v4 + 24));
    njSetTextureNum(0);
    njSetCnkBlendMode(0x2100);
    v8 = (v4 + 52);
    vC = (s32)((u8 *)&((struct { u8 pad[52]; struct { u8 b[0xc8c]; } e[1]; } *)v4)->e[M(s32, v4, 0x96f4)]);
    while ((u32)v8 < vC) {
        M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v8, 0xc);
        M(s32, M(s32, v4, 0x8), 0xc) = 0;
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v8, 0x14);
        M(f32, M(s32, v4, 0x8), 0x20) = 1.0f;
        M(f32, M(s32, v4, 0x8), 0x24) = M(f32, v8, 0x20);
        M(f32, M(s32, v4, 0x8), 0x28) = 1.0f;
        v10[0] = (M(f32, v8, 0x24) - 1.0f);
        njSetConstantMaterial(((u8 *)v10));
        ModelTreeScrollUv(M(s32, v4, 0x8), 0, ((s16)((((M(s32, v8, 0x1c)) - (M(s32, v4, 0x9700))) & 0xffff) >> 8)));
        M(s32, v4, 0x9700) = M(s32, v8, 0x1c);
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x8));
        v8 = (v8 + 0xc8c);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v40[0] = 1.0f;
    v40[1] = 1.0f;
    v40[2] = 1.0f;
    v40[3] = 1.0f;
    v38 = (v4 + 44);
    v3C = (v4 + 0x9704);
    v34 = 0;
    v8 = (v4 + 52);
    vC = (s32)((u8 *)&((struct { u8 pad[52]; struct { u8 b[0xc8c]; } e[1]; } *)v4)->e[M(s32, v4, 0x96f4)]);
    while ((u32)v8 < vC) {
        if (*(s32 *)v8 >= 2) {
            v50 = (v8 + 140);
            v54 = (v8 + 0xc8c);
            while ((u32)v50 < v54) {
                if (*(s32 *)v50) {
                    v40[0] = (1.0f - M(f32, v50, 0x8));
                    njSetConstantMaterial(((u8 *)v40));
                    *(Block12 *)((u8 *)v20) = M(Block12, v50, 24);
                    v20[3] = v30 = (M(f32, v50, 0x4) * M(f32, v50, 0x14));
                    njDrawSprite3D(((u8 *)v20), 0, 50);
                }
                v50 = (v50 + 48);
            }
        }
        v8 = (v8 + 0xc8c);
    }
    v60[0] = v60[1] = v60[2] = v60[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v60));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
