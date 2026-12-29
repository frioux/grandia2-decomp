#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 D_01010170[];
extern s32 __fixunssfsi_m100(f32);

void BtlMod100Move62Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 v30;
    s32 v34;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x12c) > 0) {
        v8 = (v4 + 0x12c);
        njSetTexture(M(s32, v4, 0x11c));
        M(f32, M(s32, v4, 0x118), 0x8) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0x118), 0xc) = M(f32, v8, 0xc);
        M(f32, M(s32, v4, 0x118), 0x10) = M(f32, v8, 0x10);
        M(s32, M(s32, v4, 0x118), 0x18) = M(s32, v8, 0x1c);
        if (!(EnvLightPickNearest((v8 + 8), a0))) {
            njCnkEasyDrawMotion(M(s32, v4, 0x118), M(s32, v8, 0x20), M(f32, v8, 0x24));
            DrawViewSet(0);
        } else {
            njCnkEasyMultiDrawMotion(M(s32, v4, 0x118), M(s32, v8, 0x20), M(f32, v8, 0x24));
        }
    }
    if (M(s32, v4, 0x154) > 0) {
        v8 = (v4 + 0x154);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njFogDisable();
        njSetTexture((v4 + 224));
        njQuadTextureStart(1);
        njSetQuadTexture(0, 0);
        v34 = UnitPartPosition(M(s32, a0, 0x58), 1);
        *(s32 *)&v10[3] = 0;
        *(s32 *)&v10[3] = 4;
        v10[0] = v10[1] = ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x70) * 0.01f) * M(f32, v8, 0xc));
        v30 = 0;
        while (v30 < 2) {
            if (0.0f < ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[v30].a) {
                *(s32 *)&v10[2] = ((struct { u8 pad[32]; struct { s32 a; } e[1]; } *)v8)->e[v30].a;
                if (1.0f <= ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[v30].a) {
                    njSetQuadTexture(((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[v30].a, (((__fixunssfsi_m100((M(f32, v8, 0x8) * 4.27819e+09f))) & (-0x1000000)) + 0xffffff));
                } else {
                    njSetQuadTexture(((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v8)->e[v30].a, (((__fixunssfsi_m100(((M(f32, v8, 0x8) * 4.27819e+09f) * ((struct { u8 pad[16]; struct { f32 a; } e[1]; } *)v8)->e[v30].a))) & (-0x1000000)) + 0xffffff));
                }
                BtlSpriteDraw3d(((u8 *)v10), D_01010170, *(f32 *)v34, M(f32, v34, 0x4), M(f32, v34, 0x8), 0.29411763f);
            }
            v30 = (v30 + 1);
        }
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
