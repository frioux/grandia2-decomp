#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern u8 btlUnitMaskPtr[];

void func_01531CB8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20;
    s32 v24;
    f32 v28;
    f32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 v3C;
    f32 v40;
    f32 v44;
    f32 v48;
    f32 v4C;
    f32 v50;
    s32 v54;
    f32 v58;
    f32 v5C;
    f32 v60;
    f32 v64;
    f32 v68;
    s32 v6C;
    f32 v70[4];
    s32 v80;
    s32 v84;
    s32 v88;
    s32 v8C;
    f32 v90;
    f32 v94;
    f32 v98;
    s32 pad9C;
    s16 vA0;
    s16 vA2;
    s16 vA4;
    s16 vA6;
    s16 vA8;
    s16 vAA;
    s16 vAC;
    s16 vAE;
    s16 vB0;
    s16 vB2;
    s32 padB4;
    s32 padB8;
    s32 padBC;
    f32 vC0[4];
    f32 vD0;
    s32 vD4;
    s32 vD8;
    s32 vDC;
    f32 vE0[4];
    f32 vF0[4];
    s32 pad100;
    s32 pad104;
    s32 pad108;
    s32 pad10C;
    s32 pad110;
    s32 pad114;
    s32 pad118;
    s32 pad11C;
    s32 v120;
    f32 v124;
    s32 pad128;
    s32 pad12C;
    f32 v130[4];
    v4 = M(s32, a0, 0x14);
    njFogDisable();
    v84 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    v8C = (v4 + 76);
    while (v84) {
        if (v84 & 1) {
            v88 = (s32 *)v8C - (s32 *)(v4 + 76);
            v80 = UnitPartPosition(v88, 1);
            v70[0] = (M(f32, *(s32 *)btlCameraShotPtr, 0x20) - *(f32 *)v80);
            *(s32 *)&v70[1] = 0;
            v70[2] = (M(f32, *(s32 *)btlCameraShotPtr, 0x28) - M(f32, v80, 0x8));
            njUnitVector(((u8 *)v70));
            EnvLightSetPosition(*(s32 *)v8C, (*(f32 *)v80 + ((v70[0] * M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v88]), 0x70)) * 2.0f)), BtlUnitBottom(v88), (M(f32, v80, 0x8) + ((v70[2] * M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v88]), 0x70)) * 2.0f)));
        }
        v84 = ((u32)v84 >> 1);
        v8C = (v8C + 4);
    }
    v90 = ((M(f32, v4, 0x9c) * 1.28f) * 1.4142135f);
    v94 = (1.0f - njCos(((s32)(M(f32, v4, 0x90) * 16384.0f))));
    v94 = ((v94 * 1.9e+02f) * 4.0f);
    if ((M(f32, v4, 0x9c) - 1.2e+02f) < v94) {
        v90 = (((v94 + 1.2e+02f) * 1.28f) * 1.4142135f);
    }
    v10[3] = v20 = v34 = v50 = 0.0f;
    v38 = v4C = v64 = v68 = 1.0f;
    v24 = v3C = v54 = v6C = (((u32)(M(f32, v4, 0x48) * 255.0f)) * 0x1010101);
    v10[1] = v2C = v44 = v5C = 0.3f;
    v10[0] = (M(f32, v4, 0x94) + (njCos(0) * v90));
    v10[2] = (M(f32, v4, 0x98) + (njSin(0) * v90));
    v28 = (M(f32, v4, 0x94) + (njCos(0x4000) * v90));
    v30 = (M(f32, v4, 0x98) + (njSin(0x4000) * v90));
    v40 = (M(f32, v4, 0x94) + (njCos(0xc000) * v90));
    v48 = (M(f32, v4, 0x98) + (njSin(0xc000) * v90));
    v58 = (M(f32, v4, 0x94) + (njCos(0x8000) * v90));
    v60 = (M(f32, v4, 0x98) + (njSin(0x8000) * v90));
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 48));
    njSetTextureNum(0);
    njDrawTexture3D(((u8 *)v10), 4, 1);
    if (M(s32, v4, 0x7c)) {
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        njCnkSetEasyMultiLight(0);
        njCnkSetEasyMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetEasyMultiLightMatrices();
        vA2 = 200;
        vA0 = 200;
        vA4 = vA6 = (vA0 >> 1);
        vAA = 0;
        vA8 = 0;
        vAE = 255;
        vAC = 255;
        vB0 = 0;
        vB2 = 0;
        vC0[3] = vD0 = 1.0f;
        vD4 = 0;
        vD8 = (v4 + 48);
        vDC = ((u8 *)&vA0);
        v98 = 0;
        v8C = 0;
        while (v98 < M(f32, v4, 0x9c)) {
            if (!(!(M(s32, v4, 0x80) > v8C) || (M(s32, v4, 0x80) > (v8C + 30)))) {
                if (v98 == 0.0f) {
                    v94 = 0.0f;
                    v120 = 0xffff;
                } else {
                    v94 = ((f32)(((double)(v98 * 2.0f)) * 3.141592));
                    v84 = ((s32)(v94 / 1.2e+02f));
                    v120 = (0x10000 / v84);
                }
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 6);
                vE0[0] = (njCos(((((M(s32, v4, 0x80)) - v8C) * 0x4000) / 30)) - 1.0f);
                vE0[1] = vE0[2] = vE0[3] = 0.0f;
                njSetConstantMaterial(((u8 *)vE0));
                njSetTexture(M(s32, v4, 0x4));
                v90 = (((f32)((M(s32, v4, 0x80)) - v8C)) / 3e+01f);
                M(f32, *(s32 *)v4, 0xc) = ((v90 * 3.5e+02f) + 5e+01f);
                v80 = v120;
                while (!(0xffff < v80)) {
                    M(f32, *(s32 *)v4, 0x8) = (M(f32, v4, 0x94) + (njCos(v80) * v98));
                    M(f32, *(s32 *)v4, 0x10) = (M(f32, v4, 0x98) + (njSin(v80) * v98));
                    M(s32, *(s32 *)v4, 0x18) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
                    njCnkEasyMultiDrawObject(*(s32 *)v4);
                    v80 = (v80 + v120);
                }
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 10);
                vE0[0] = (njCos(((((M(s32, v4, 0x80)) - v8C) * 0x4000) / 30)) * 0.3f);
                vE0[1] = vE0[2] = vE0[3] = 1.0f;
                njSetConstantMaterial(((u8 *)vE0));
                vC0[1] = (M(f32, *(s32 *)v4, 0xc) - 5e+01f);
                v80 = v120;
                while (!(0xffff < v80)) {
                    vC0[0] = (M(f32, v4, 0x94) + (njCos(v80) * v98));
                    vC0[2] = (M(f32, v4, 0x98) + (njSin(v80) * v98));
                    njDrawSprite3D(((u8 *)vC0), 0, 50);
                    v80 = (v80 + v120);
                }
            }
            v98 = (v98 + 1.2e+02f);
            v8C = (v8C + 17);
        }
    }
    if (M(s32, v4, 0x84)) {
        vF0[0] = (M(f32, v4, 0x8c) - 1.0f);
        vF0[1] = vF0[2] = vF0[3] = 0.0f;
        njSetConstantMaterial(((u8 *)vF0));
        njControl3D(0x820);
        njSetConstantAttr(0xffffffff, 0x1800);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njSetTexture((v4 + 28));
        M(f32, M(s32, v4, 0x8), 0x8) = M(f32, M(s32, v4, 0xc), 0x8) = M(f32, v4, 0x94);
        M(f32, M(s32, v4, 0x8), 0xc) = M(f32, M(s32, v4, 0xc), 0xc) = 0.3f;
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, M(s32, v4, 0xc), 0x10) = M(f32, v4, 0x98);
        v124 = (1.0f - njCos(((s32)(M(f32, v4, 0x90) * 16384.0f))));
        v90 = (2.0f - (M(f32, v4, 0x90) * 1.5f));
        v94 = (1.0f - ((1.0f - v124) * (1.0f - v124)));
        v98 = (v90 * v90);
        M(f32, M(s32, v4, 0x8), 0x20) = M(f32, M(s32, v4, 0x8), 0x28) = (v94 * 4.0f);
        M(f32, M(s32, v4, 0x8), 0x24) = v98;
        M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x28) = (v124 * 4.0f);
        M(f32, M(s32, v4, 0xc), 0x24) = (v90 * 1.3f);
        njCnkSetEasyMultiAmbient(1.0f, 1.0f, 1.0f);
        njCnkSetEasyMultiLight(0);
        njCnkSetEasyMultiLightMatrices();
        njCnkEasyMultiDrawObject(M(s32, v4, 0x8));
        njCnkEasyMultiDrawObject(M(s32, v4, 0xc));
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v130[0] = v130[1] = v130[2] = v130[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v130));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
