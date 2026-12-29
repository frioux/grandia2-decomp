#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlFxTexListPtr[];
extern u8 gFxMod193Sprite[];
extern s32 __fixunssfsi_m193(f32);

void BtlMod193DrawPost(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 v30;
    s32 v34;
    s32 v38;
    if (((M(f32, a0, 0xc) <= 0.0f) || (M(s32, M(s32, a0, 0x11c), 0xab0) < 0))) {
    } else {
        njFogDisable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture(*(s32 *)btlFxTexListPtr);
        njQuadTextureStart(1);
        njSetQuadTexture(0, 0);
        v30 = UnitPartPosition(*(s32 *)a0, 17);
        v38 = M(s32, a0, 0x11c);
        *(s32 *)&v10[3] = 0;
        v34 = 0;
        for (; v34 < 2; v34 = (v34 + 1)) {
            if (((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a <= 0.0f) continue;
            *(s32 *)&v10[2] = ((struct { u8 pad[0xabc]; struct { s32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a;
            v10[0] = v10[1] = ((((struct { u8 pad[0xab8]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a + 1.0f) + ((1.0f - ((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a) * 0.5f));
            njSetQuadTexture((v34 + 15), (((__fixunssfsi_m193((((M(f32, a0, 0xc) * 4.27819e+09f) * ((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a) * (((((f32)(syRand())) / 32768.0f) * 0.3f) + 0.7f)))) & (-0x1000000)) + 0xa0e0ff));
            BtlSpriteDraw3d(((u8 *)v10), gFxMod193Sprite, *(f32 *)v30, M(f32, v30, 0x4), M(f32, v30, 0x8), 0.0f);
        }
        if (M(s32, v38, 0xab0) < 4) {
            v30 = UnitPartPosition(M(s32, v38, 0xab0), 1);
            v34 = 2;
            for (; v34 < 4; v34 = (v34 + 1)) {
                if (((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a <= 0.0f) continue;
                *(s32 *)&v10[2] = ((struct { u8 pad[0xabc]; struct { s32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a;
                v10[0] = v10[1] = ((((struct { u8 pad[0xab8]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a + 2.0f) + ((1.0f - ((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a) * 0.5f));
                njSetQuadTexture((v34 + 13), (((__fixunssfsi_m193((((M(f32, a0, 0xc) * 4.27819e+09f) * ((struct { u8 pad[0xab4]; struct { f32 a; u8 p[8]; } e[1]; } *)v38)->e[v34].a) * (((((f32)(syRand())) / 32768.0f) * 0.3f) + 0.7f)))) & (-0x1000000)) + 0xa0e0ff));
                BtlSpriteDraw3d(((u8 *)v10), gFxMod193Sprite, *(f32 *)v30, M(f32, v30, 0x4), M(f32, v30, 0x8), 0.0f);
            }
        }
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
