#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlCameraShotPtr[];
extern f32 func_016539A8(s32, s32);
extern f32 func_01653B40(s32, s32);
extern f32 func_01653C20(s32, s32);

void func_016509E8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    s32 pad10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    s32 pad50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    s32 v60;
    f32 v64;
    f32 v68;
    s32 v6C;
    f32 v70[4];
    u8 v80[0x30];
    s32 vB0;
    s32 padB4;
    s32 padB8;
    s32 padBC;
    f32 vC0[4];
    s32 vD0;
    f32 vD4;
    f32 vD8;
    s32 vDC;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 48);
    njFogDisable();
    v64 = func_01653B40(v8, M(s32, a0, 0xc));
    v68 = func_01653C20(v8, M(s32, a0, 0xc));
    if (!(!(0.0f < v64) || !(0.0f < v68))) {
        M(f32, M(s32, v4, 0x4), 0x8) = M(f32, M(s32, v4, 0xd0), 0x80);
        switch (M(s32, v8, 0x28)) {
        case 0:
            M(f32, M(s32, v4, 0x4), 0xc) = (M(f32, v8, 0x2c) + M(f32, UnitPartPosition(*(s32 *)(M(s32, v4, 0xd0)), 1), 0x4));
            break;
        case 1:
        default:
            M(f32, M(s32, v4, 0x4), 0xc) = M(f32, v8, 0x2c);
            break;
        }
        M(f32, M(s32, v4, 0x4), 0x10) = M(f32, M(s32, v4, 0xd0), 0x88);
        M(f32, M(s32, v4, 0x4), 0x20) = M(f32, M(s32, v4, 0x4), 0x24) = M(f32, M(s32, v4, 0x4), 0x28) = v64;
        v6C = M(s32, M(s32, v4, 0x4), 0x2c);
        M(s32, v6C, 0x18) = M(s32, v4, 0xec);
        v6C = M(s32, v6C, 0x30);
        M(s32, v6C, 0x18) = M(s32, v4, 0xf0);
        njControl3D(0x8800);
        njSetConstantAttr(0xffffffff, 0x1900);
        v70[0] = (v68 - 1.0f);
        v70[1] = v70[2] = v70[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v70));
        njSetCnkBlendMode(0x2100);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njSetTexture((v4 + 20));
        njCnkGaMultiDrawObject(M(s32, v4, 0x4));
    }
    v68 = func_016539A8(v8, M(s32, a0, 0xc));
    if (0.0f < v68) {
        *(Block12 *)((u8 *)v70) = M(Block12, M(s32, v4, 0xd0), 128);
        switch (M(s32, v8, 0x28)) {
        case 0:
            v70[1] = (M(f32, v8, 0x2c) + M(f32, UnitPartPosition(*(s32 *)(M(s32, v4, 0xd0)), 1), 0x4));
            break;
        case 1:
        default:
            v70[1] = M(f32, v8, 0x2c);
            break;
        }
            vC0[0] = (v70[0] - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            vC0[1] = (v70[1] - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            vC0[2] = (v70[2] - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)vC0));
            njColorBlendingMode(0, 8);
            njColorBlendingMode(1, 10);
            njDrawPolygon3DExStart(1);
            v60 = 0;
            vD0 = M(s32, v4, 0x190);
            for (; v60 < M(s32, v4, 0x194); v60 = (v60 + 1), vD0 = (vD0 + 140)) {
                if (M(s32, v4, 0x198) < 2) {
                    if (!(0.0f < njInnerProduct(((u8 *)vC0), (vD0 + 92)))) continue;
                }
                switch (M(s32, v4, 0x198)) {
                case 0:
                    v64 = 0.0f;
                    vD4 = njInnerProduct((v4 + 244), (vD0 + 92));
                    vD8 = njInnerProduct((v4 + 0x100), (vD0 + 92));
                    if (0.0f < vD4) {
                        v64 = (v64 + vD4);
                    }
                    if (0.0f < vD8) {
                        v64 = (v64 + vD8);
                    }
                    break;
                case 1:
                    v64 = 2.0f;
                    break;
                default:
                    v64 = 0.0f;
                    vD4 = njInnerProduct((v4 + 244), (vD0 + 92));
                    vD8 = njInnerProduct((v4 + 0x100), (vD0 + 92));
                    v64 = (0.0f < vD4 ? (v64 + vD4) : (v64 - vD4));
                    v64 = (0.0f < vD8 ? (v64 + vD8) : (v64 - vD8));
                    break;
                }
                if (0.0f < v64) {
                    if (1.0f < v64) {
                        vDC = ((((u32)(v68 * 255.0f)) * 0x1000000) | 0xff0000);
                    } else {
                        vDC = ((((u32)((v68 * 255.0f) * v64)) * 0x1000000) | (((u32)(v64 * 255.0f)) * 0x10000));
                    }
                    if (0.5f < v64) {
                        vDC = (vDC | (((u32)(((v64 - 0.5f) / 1.5f) * 255.0f)) * 0x101));
                    }
                    vB0 = (vD0 + 104);
                    v6C = ((u8 *)v80);
                    *(f32 *)v6C = ((v70[0] + *(f32 *)vD0) + *(f32 *)vB0);
                    M(f32, v6C, 0x4) = ((v70[1] + M(f32, vD0, 0x4)) + M(f32, vB0, 0x4));
                    M(f32, v6C, 0x8) = ((v70[2] + M(f32, vD0, 0x8)) + M(f32, vB0, 0x8));
                    M(s32, v6C, 0xc) = vDC;
                    vB0 = (vB0 + 12);
                    v6C = (v6C + 16);
                    *(f32 *)v6C = ((v70[0] + *(f32 *)vD0) + *(f32 *)vB0);
                    M(f32, v6C, 0x4) = ((v70[1] + M(f32, vD0, 0x4)) + M(f32, vB0, 0x4));
                    M(f32, v6C, 0x8) = ((v70[2] + M(f32, vD0, 0x8)) + M(f32, vB0, 0x8));
                    M(s32, v6C, 0xc) = vDC;
                    vB0 = (vB0 + 12);
                    v6C = (v6C + 16);
                    *(f32 *)v6C = ((v70[0] + *(f32 *)vD0) + *(f32 *)vB0);
                    M(f32, v6C, 0x4) = ((v70[1] + M(f32, vD0, 0x4)) + M(f32, vB0, 0x4));
                    M(f32, v6C, 0x8) = ((v70[2] + M(f32, vD0, 0x8)) + M(f32, vB0, 0x8));
                    M(s32, v6C, 0xc) = vDC;
                    njDrawPolygon3DExSetData(((u8 *)v80), 3);
                }
            }
        njDrawPolygon3DExEnd();
    }
    v70[0] = v70[1] = v70[2] = v70[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v70));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
    njFogEnable();
}
