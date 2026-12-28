#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern u8 D_01417E40[];

void func_01415890(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    u8 v10[0x60];
    s32 v70;
    s32 v74;
    s32 pad78;
    s32 pad7C;
    u8 v80[0x40];
    f32 vC0[4];
    s32 vD0;
    s32 vD4;
    s32 vD8;
    f32 vDC;
    f32 vE0[4];
    f32 vF0;
    s32 padF4;
    s32 vF8;
    s32 vFC;
    s16 v100;
    s16 v102;
    s16 v104;
    s16 v106;
    s16 v108;
    s16 v10A;
    s16 v10C;
    s16 v10E;
    s16 v110;
    s16 v112;
    s32 pad114;
    s32 pad118;
    s32 pad11C;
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
    vD0 = (v4 + 0x158);
    vD4 = (v4 + 0x1c8);
    njDrawTexture3DExStart(1);
    while ((u32)vD0 < vD4) {
        if (0.0f < M(f32, vD0, 0x28)) {
            njUnitMatrix(((u8 *)v80));
            vDC = (M(f32, vD0, 0x2c) * 128.0f);
            njTranslate(((u8 *)v80), M(f32, vD0, 0x8), M(f32, vD0, 0xc), M(f32, vD0, 0x10));
            njRotateXYZ(((u8 *)v80), M(s32, vD0, 0x30), M(s32, vD0, 0x34), 0);
            njRotateY(((u8 *)v80), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)));
            njScale(((u8 *)v80), M(f32, vD0, 0x2c), M(f32, vD0, 0x2c), M(f32, vD0, 0x2c));
            vD8 = (((u32)(M(f32, vD0, 0x28) * 255.0f)) * 0x1010101);
            v74 = D_01417E40;
            v70 = ((u8 *)v10);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vD8;
            v70 = (v70 + 24);
            v74 = (v74 + 12);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vD8;
            v70 = (v70 + 24);
            v74 = (v74 + 12);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vD8;
            v70 = (v70 + 24);
            v74 = (v74 + 12);
            njCalcPoint(((u8 *)v80), v74, v70);
            M(s32, v70, 0x14) = vD8;
            njDrawTexture3DExSetData(((u8 *)v10), 4);
            vD8 = ((((u32)(M(f32, vD0, 0x28) * 255.0f)) * 0x1000000) | (((u32)(M(f32, vD0, 0x28) * 31.0f)) * 0x10101));
            v70 = ((u8 *)v10);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vD8;
            v70 = (v70 + 24);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vD8;
            v70 = (v70 + 24);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vD8;
            v70 = (v70 + 24);
            M(f32, v70, 0x4) = 0.3f;
            M(s32, v70, 0x14) = vD8;
            njDrawTexture3DExSetData(((u8 *)v10), 4);
        }
        vD0 = (vD0 + 56);
    }
    njDrawTexture3DExEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v130[0] = 1.0f;
    v130[1] = 0.078431375f;
    v130[2] = 0.078431375f;
    v130[3] = 0.11764706f;
    njSetConstantMaterial(((u8 *)v130));
    njControl3D(32);
    v102 = 128;
    v100 = 128;
    v104 = v106 = (v100 >> 1);
    v10A = 0;
    v108 = 0;
    v10E = 255;
    v10C = 255;
    v112 = 0;
    vF8 = (v4 + 0x13c);
    vFC = ((u8 *)&v100);
    vD8 = (v4 + 0x1c8);
    vD4 = (v4 + 0xcc8);
    while ((u32)vD8 < vD4) {
        if (*(s32 *)vD8 == 1) {
            vDC = (M(f32, vD8, 0x20) + 1.0f);
            v120 = (M(f32, vD8, 0x8) + (M(f32, vD8, 0x14) * vDC));
            v124 = (M(f32, vD8, 0xc) + (M(f32, vD8, 0x18) * vDC));
            v128 = (M(f32, vD8, 0x10) + (M(f32, vD8, 0x1c) * vDC));
            vC0[0] = (v120 - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            vC0[1] = (v124 - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            vC0[2] = (v128 - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)vC0));
            vDC = ((M(f32, vD8, 0x20) + 1.0f) * 128.0f);
            v110 = ((M(s32, vD8, 0x4)) >> 1);
            vE0[0] = (v120 - (vC0[0] * vDC));
            vE0[1] = (v124 - (vC0[1] * vDC));
            vE0[2] = (v128 - (vC0[2] * vDC));
            vE0[3] = vF0 = 1.0f;
            njDrawSprite3D(((u8 *)vE0), 0, M(s32, vD8, 0x28));
        }
        vD8 = (vD8 + 44);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v140[0] = v140[1] = v140[2] = v140[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v140));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
