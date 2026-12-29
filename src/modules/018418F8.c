#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlFrameCountPtr[];
extern u8 gFxMod184Sprite[];

void BtlMod184Attack1Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    u32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 pad3C;
    f32 v40;
    f32 v44;
    f32 v48;
    s32 pad4C;
    f32 v50;
    f32 v54;
    f32 v58;
    s32 pad5C;
    f32 v60;
    f32 v64;
    f32 v68;
    s32 pad6C;
    f32 v70;
    f32 v74;
    f32 v78;
    s32 pad7C;
    f32 v80;
    f32 v84;
    f32 v88;
    s32 pad8C;
    f32 v90;
    f32 v94;
    f32 v98;
    s32 pad9C;
    f32 vA0;
    f32 vA4;
    f32 vA8;
    s32 padAC;
    f32 vB0[4];
    s32 padC0;
    s32 padC4;
    s32 padC8;
    s32 padCC;
    v4 = M(s32, a0, 0x118);
    njSetTexture(M(s32, a0, 0x24));
    vC = (v4 + 0xd74);
    v8 = 0;
    for (; v8 < 4; v8 = (v8 + 1), vC = (vC + 96)) {
        if (*(s32 *)vC <= 0) continue;
        M(f32, M(s32, a0, 0x20), 0x8) = M(f32, vC, 0x8);
        M(f32, M(s32, a0, 0x20), 0xc) = M(f32, vC, 0xc);
        M(f32, M(s32, a0, 0x20), 0x10) = M(f32, vC, 0x10);
        M(s32, M(s32, a0, 0x20), 0x18) = M(s32, vC, 0x3c);
        M(s32, M(s32, a0, 0x20), 0x14) = M(s32, vC, 0x48);
        if (!EnvLightPickNearest((vC + 8), a0)) {
            njCnkEasyDrawMotion(M(s32, a0, 0x20), M(s32, vC, 0x54), M(f32, vC, 0x58));
        } else {
            njCnkEasyMultiDrawMotion(M(s32, a0, 0x20), M(s32, vC, 0x54), M(f32, vC, 0x58));
        }
    }
    DrawViewSet(0);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    if (0.0f < M(f32, v4, 0xd68)) {
        njDrawPolygon3DExStart(1);
        vC = 0;
        while (vC < 10) {
            ((struct { struct { s32 a; u8 p[12]; } e[9]; } *)&v1C)->e[vC].a = ((((u32)((M(f32, v4, 0xd68) * 4.27819e+09f) * ((njSin((((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 63) * 0x200)) * 0.5f) + 0.5f))) & (-0x1000000)) + 0x7f0000);
            vC = (vC + 1);
        }
        v10 = v90 = M(f32, v4, 0xd7c);
        v14 = v94 = M(f32, v4, 0xd80);
        v18 = v98 = M(f32, v4, 0xd84);
        vC = 1;
        while (vC < 4) {
            v8 = ((s32)((((double)atan2f((((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a - M(f32, v4, 0xd7c)), (((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a - M(f32, v4, 0xd84)))) * 65536.0) / 6.283184));
            v20 = vA0 = ((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a;
            v24 = vA4 = ((struct { u8 pad[0xd80]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a;
            v28 = vA8 = ((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a;
            v30 = (v10 + (njSin((v8 + 0x4000)) * 2.0f));
            v50 = (v10 + (njSin(v8) * 2.8368795f));
            v70 = (v10 + (njSin((v8 - 0x4000)) * 2.0f));
            v38 = (v18 + (njCos((v8 + 0x4000)) * 2.0f));
            v58 = (v18 + (njCos(v8) * 2.8368795f));
            v78 = (v18 + (njCos((v8 - 0x4000)) * 2.0f));
            v34 = v74 = (v14 + 1.4184397f);
            v54 = (v14 + 2.8368795f);
            v40 = (v20 + (njSin((v8 + 0x4000)) * 2.0f));
            v60 = (v20 + (njSin(v8) * 2.8368795f));
            v80 = (v20 + (njSin((v8 - 0x4000)) * 2.0f));
            v48 = (v28 + (njCos((v8 + 0x4000)) * 2.0f));
            v68 = (v28 + (njCos(v8) * 2.8368795f));
            v88 = (v28 + (njCos((v8 - 0x4000)) * 2.0f));
            v44 = v84 = (v24 + 1.4184397f);
            v64 = (v24 + 2.8368795f);
            njDrawPolygon3DExSetData(((u8 *)&v10), 10);
            vC = (vC + 1);
        }
        vC = 1;
        while (vC < 4) {
            v10 = v50 = v90 = ((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a;
            v14 = v94 = ((struct { u8 pad[0xd80]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a;
            v18 = v58 = v98 = ((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a;
            if (vC == 1) {
                v8 = ((s32)((((double)atan2f((M(f32, v4, 0xe9c) - ((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a), (M(f32, v4, 0xea4) - ((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a))) * 65536.0) / 6.283184));
                v20 = v60 = vA0 = M(f32, v4, 0xe9c);
                v24 = vA4 = M(f32, v4, 0xea0);
                v28 = v68 = vA8 = M(f32, v4, 0xea4);
            } else {
                v8 = ((s32)((((double)atan2f((((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[(vC - 1)].a - ((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a), (((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[(vC - 1)].a - ((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[vC].a))) * 65536.0) / 6.283184));
                v20 = v60 = vA0 = ((struct { u8 pad[0xd7c]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[(vC - 1)].a;
                v24 = vA4 = ((struct { u8 pad[0xd80]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[(vC - 1)].a;
                v28 = v68 = vA8 = ((struct { u8 pad[0xd84]; struct { f32 a; u8 p[92]; } e[1]; } *)v4)->e[(vC - 1)].a;
            }
            v30 = (v10 + (njSin((v8 + 0x4000)) * 2.0f));
            v70 = (v10 + (njSin((v8 - 0x4000)) * 2.0f));
            v38 = (v18 + (njCos((v8 + 0x4000)) * 2.0f));
            v78 = (v18 + (njCos((v8 - 0x4000)) * 2.0f));
            v34 = v74 = (v14 + 2.0f);
            v54 = (v14 + 4.0f);
            v40 = (v20 + (njSin((v8 + 0x4000)) * 2.0f));
            v80 = (v20 + (njSin((v8 - 0x4000)) * 2.0f));
            v48 = (v28 + (njCos((v8 + 0x4000)) * 2.0f));
            v88 = (v28 + (njCos((v8 - 0x4000)) * 2.0f));
            v44 = v84 = (v24 + 2.0f);
            v64 = (v24 + 4.0f);
            njDrawPolygon3DExSetData(((u8 *)&v10), 10);
            vC = (vC + 1);
        }
        njDrawPolygon3DExEnd();
    }
    njSetTexture((v4 + 4));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v8 = ((M(s32, a0, 0x118)) + 0x108);
    *(s32 *)&vB0[2] = 0;
    *(s32 *)&vB0[3] = 0;
    vC = 0;
    for (; vC < 72; vC = (vC + 1), v8 = (v8 + 44)) {
        if (*(s32 *)v8 <= 0) continue;
        vB0[0] = vB0[1] = M(f32, v8, 0x8);
        njSetQuadTexture(M(s32, v8, 0xc), ((((u32)(M(f32, v8, 0x4) * 4.27819e+09f)) & (-0x1000000)) + 0xffffff));
        BtlSpriteDraw3d(((u8 *)vB0), gFxMod184Sprite, M(f32, v8, 0x14), M(f32, v8, 0x18), M(f32, v8, 0x1c), 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
