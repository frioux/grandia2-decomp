#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern u8 D_01247D90[];

void BtlMod124Draw2(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    u8 v10[0x60];
    s32 v70;
    s32 v74;
    s32 pad78;
    s32 pad7C;
    u8 v80[0x40];
    s32 vC0;
    s32 vC4;
    s32 vC8;
    f32 vCC;
    f32 vD0[4];
    f32 vE0;
    s32 padE4;
    s32 vE8;
    s32 vEC;
    s16 vF0;
    s16 vF2;
    s16 vF4;
    s16 vF6;
    s16 vF8;
    s16 vFA;
    s16 vFC;
    s16 vFE;
    s16 v100;
    s16 v102;
    s32 pad104;
    s32 pad108;
    s32 pad10C;
    f32 v110[4];
    f32 v120;
    f32 v124;
    f32 v128;
    s32 pad12C;
    f32 v130[4];
    f32 v140[4];
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v70 = ((u8 *)v10);
    M(s32, v70, 0xc) = 0;
    M(s32, v70, 0x10) = 0;
    v70 = (v70 + 24);
    M(f32, v70, 0xc) = 1.0f;
    M(s32, v70, 0x10) = 0;
    v70 = (v70 + 24);
    M(s32, v70, 0xc) = 0;
    M(f32, v70, 0x10) = 1.0f;
    v70 = (v70 + 24);
    M(f32, v70, 0xc) = 1.0f;
    M(f32, v70, 0x10) = 1.0f;
    njSetTexture((v4 + 20));
    njSetTextureNum(0);
    vC0 = (v4 + 0x158);
    vC4 = (v4 + 0x1c8);
    njDrawTexture3DExStart(1);
    while ((u32)vC0 < vC4) {
        if (0.0f < M(f32, vC0, 0x28)) {
            njUnitMatrix(((u8 *)v80));
            vCC = (M(f32, vC0, 0x2c) * 128.0f);
            njTranslate(((u8 *)v80), M(f32, vC0, 0x8), M(f32, vC0, 0xc), M(f32, vC0, 0x10));
            njRotateXYZ(((u8 *)v80), M(s32, vC0, 0x30), M(s32, vC0, 0x34), 0);
            njScale(((u8 *)v80), M(f32, vC0, 0x2c), M(f32, vC0, 0x2c), M(f32, vC0, 0x2c));
            vC8 = (((u32)(M(f32, vC0, 0x28) * 255.0f)) * 0x1010101);
            v74 = D_01247D90;
            v70 = ((u8 *)v10);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vC8;
            v70 = (v70 + 24);
            v74 = (v74 + 12);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vC8;
            v70 = (v70 + 24);
            v74 = (v74 + 12);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vC8;
            v70 = (v70 + 24);
            v74 = (v74 + 12);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vC8;
            njDrawTexture3DExSetData(((u8 *)v10), 4);
            vC8 = ((((u32)(M(f32, vC0, 0x28) * 255.0f)) * 0x1000000) | (((u32)(M(f32, vC0, 0x28) * 31.0f)) * 0x10101));
            v70 = ((u8 *)v10);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vC8;
            v70 = (v70 + 24);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vC8;
            v70 = (v70 + 24);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vC8;
            v70 = (v70 + 24);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vC8;
            njDrawTexture3DExSetData(((u8 *)v10), 4);
        }
        vC0 = (vC0 + 56);
    }
    njDrawTexture3DExEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v130[0] = 1.0f;
    v130[1] = 0.50980395f;
    v130[2] = 0.39215687f;
    v130[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v130));
    njControl3D(32);
    vF2 = 128;
    vF0 = 128;
    vF4 = vF6 = (vF0 >> 1);
    vFA = 0;
    vF8 = 0;
    vFE = 255;
    vFC = 255;
    v102 = 0;
    vE8 = (v4 + 0x13c);
    vEC = ((u8 *)&vF0);
    vC8 = (v4 + 0x1c8);
    vC4 = (v4 + 0xcc8);
    while ((u32)vC8 < vC4) {
        if (*(s32 *)vC8 == 1) {
            vCC = (M(f32, vC8, 0x20) + 1.0f);
            v120 = (M(f32, vC8, 0x8) + (M(f32, vC8, 0x14) * vCC));
            v124 = (M(f32, vC8, 0xc) + (M(f32, vC8, 0x18) * vCC));
            v128 = (M(f32, vC8, 0x10) + (M(f32, vC8, 0x1c) * vCC));
            v110[0] = (v120 - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            v110[1] = (v124 - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            v110[2] = (v128 - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)v110));
            vCC = ((M(f32, vC8, 0x20) + 1.0f) * 128.0f);
            v100 = ((M(s32, vC8, 0x4)) >> 1);
            vD0[0] = (v120 - (v110[0] * vCC));
            vD0[1] = (v124 - (v110[1] * vCC));
            vD0[2] = (v128 - (v110[2] * vCC));
            vD0[3] = vE0 = 1.0f;
            njDrawSprite3D(((u8 *)vD0), 0, M(s32, vC8, 0x28));
        }
        vC8 = (vC8 + 44);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v140[0] = v140[1] = v140[2] = v140[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v140));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
