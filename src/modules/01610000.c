#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 FxMod161Update();

s32 FxMod161Entry(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    s32 v28;
    M(s32, a0, 0x14) = BattleAlloc(240);
    v4 = M(s32, a0, 0x14);
    v28 = (v4 + 80);
    v14 = 0;
    v10 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    v8 = *(s32 *)btlUnitsPtr;
    while (v10 > 0) {
        if (v10 & 1) {
            if (!v14) {
                v18 = v1C = M(f32, v8, 0x80);
                v20 = v24 = M(f32, v8, 0x88);
                v14 = (v14 + 1);
            } else {
                if (M(f32, v8, 0x80) < v18) {
                    v18 = M(f32, v8, 0x80);
                } else if (M(f32, v8, 0x80) > v1C) {
                    v1C = M(f32, v8, 0x80);
                }
                if (M(f32, v8, 0x88) < v20) {
                    v20 = M(f32, v8, 0x88);
                } else if (M(f32, v8, 0x88) > v24) {
                    v24 = M(f32, v8, 0x88);
                }
            }
        }
        v10 = (v10 >> 1);
        v8 = (v8 + 0x254);
    }
    M(f32, v4, 0x44) = ((v18 + v1C) * 0.5f);
    M(f32, v4, 0x48) = ((v20 + v24) * 0.5f);
    M(s32, v4, 0x4c) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
    v10 = 15;
    M(s32, v28, 0x90) = (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v10) ? -16 : 16);
    vC = 0;
    while (vC < 4) {
        ((struct { u8 pad[24]; struct { f32 a; u8 p[24]; } e[1]; } *)v28)->e[vC].a = 0.3f;
        ((struct { u8 pad[32]; struct { f32 a; u8 p[24]; } e[1]; } *)v28)->e[vC].a = (vC & 1 ? 0.0f : 1.0f);
        ((struct { u8 pad[36]; struct { f32 a; u8 p[24]; } e[1]; } *)v28)->e[vC].a = (vC & 2 ? 0.0f : 1.0f);
        ((struct { u8 pad[40]; struct { s32 a; u8 p[24]; } e[1]; } *)v28)->e[vC].a = 0;
        ((struct { u8 pad[44]; struct { s32 a; u8 p[24]; } e[1]; } *)v28)->e[vC].a = 0;
        vC = (vC + 1);
    }
    M(s32, v28, 0x8c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v28, 0x84) = 0;
    v8 = M(s32, a0, 0x18);
    if (*(s32 *)v8 >= 4) {
        M(s32, v4, 0xec) = *(s32 *)(M(s32, v8, 0x120));
    } else {
        M(s32, v4, 0xec) = 0;
    }
    return FxMod161Update;
}
