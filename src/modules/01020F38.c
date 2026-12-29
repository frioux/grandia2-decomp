#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod102Move67Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    struct { f32 x, y, z, u, v; s32 c; } p[66];
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v670;
    s32 pad674;
    s32 pad678;
    s32 pad67C;
    struct { f32 x, y, z; s32 c; } q[66];
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } vAA0;
    f32 vAA4;
    s32 padAA8;
    s32 padAAC;
    f32 vAB0[4];
    s32 vAC0;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } vAC4;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x2c) > 0) {
        v8 = (v4 + 44);
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10[0] = (M(f32, v8, 0x8) - 1.0f);
        v10[1] = v10[2] = v10[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v10));
        M(f32, *(s32 *)v4, 0x8) = M(f32, v8, 0xc);
        M(f32, *(s32 *)v4, 0xc) = M(f32, v8, 0x10);
        M(f32, *(s32 *)v4, 0x10) = M(f32, v8, 0x14);
        njCnkEasyDrawObject(*(s32 *)v4);
        v20[0] = v20[1] = v20[2] = v20[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v20));
        njControl3D(0x100);
    }
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    if (M(s32, v4, 0x50) > 0) {
        v8 = (v4 + 80);
        njSetTexture((v4 + 12));
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        *(u32 *)&v670 = 0xffffffff;
        v670.sb[3] = ((s32)(M(f32, v8, 0x8) * 255.0f));
        v30 = 0;
        while (v30 < 66) {
            p[v30].y = 0;
            p[v30].c = v670.w;
            v30 = (v30 + 1);
        }
        v30 = 0;
        while (v30 < 33) {
            p[(v30 * 2)].u = p[((v30 * 2) + 1)].u = (((f32)v30) * 0.15625f);
            p[(v30 * 2)].v = 0.98f;
            p[((v30 * 2) + 1)].v = 0;
            p[(v30 * 2)].x = (M(f32, v8, 0x18) * njSin((v30 * 0x800)));
            p[((v30 * 2) + 1)].x = (M(f32, v8, 0x1c) * njSin((v30 * 0x800)));
            p[(v30 * 2)].z = (M(f32, v8, 0x18) * njCos((v30 * 0x800)));
            p[((v30 * 2) + 1)].z = (M(f32, v8, 0x1c) * njCos((v30 * 0x800)));
            v30 = (v30 + 1);
        }
        njPushMatrixEx();
        njTranslate(0, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14));
        njRotateXYZ(0, -0x800, 0, M(s32, v8, 0x20));
        njDrawTexture3DExSetData(((u8 *)p), 66);
        njPopMatrixEx();
        njDrawTexture3DExEnd();
    }
    if (0.0f < M(f32, v4, 0x74)) {
        v670.w = (v4 + 116);
        vAA0.w = 0xffffffff;
        vAA0.sb[3] = ((s32)((*(f32 *)v670.w * 112.0f) * M(f32, v4, 0x78)));
        v30 = 0;
        while (v30 < 66) {
            q[v30].c = vAA0.w;
            v30 = (v30 + 1);
        }
        njPushMatrixEx();
        njTranslate(0, M(f32, v670.w, 0x10), M(f32, v670.w, 0x14), M(f32, v670.w, 0x18));
        njDrawPolygon3DExStart(1);
        v8 = 0;
        while (v8 < 16) {
            v30 = 0;
            while (v30 < 33) {
                q[(v30 * 2)].y = ((njCos((v8 * 0x800)) * 1.5e+02f) * M(f32, v670.w, 0x8));
                q[((v30 * 2) + 1)].y = ((njCos(((v8 + 1) * 0x800)) * 1.5e+02f) * M(f32, v670.w, 0x8));
                vAA4 = ((njSin((v8 * 0x800)) * 1.5e+02f) * M(f32, v670.w, 0x8));
                q[(v30 * 2)].x = (vAA4 * njSin((v30 * 0x800)));
                q[(v30 * 2)].z = (vAA4 * njCos((v30 * 0x800)));
                vAA4 = ((njSin(((v8 + 1) * 0x800)) * 1.5e+02f) * M(f32, v670.w, 0x8));
                q[((v30 * 2) + 1)].x = (vAA4 * njSin((v30 * 0x800)));
                q[((v30 * 2) + 1)].z = (vAA4 * njCos((v30 * 0x800)));
                v30 = (v30 + 1);
            }
            njDrawPolygon3DExSetData(((u8 *)q), 66);
            v8 = (v8 + 1);
        }
        njDrawPolygon3DExEnd();
        njPopMatrixEx();
    }
    if (0.0f < M(f32, v4, 0x74)) {
        vAA0.w = (v4 + 144);
        v30 = memAlloc(0xc00);
        njSetTexture((v4 + 12));
        njSetTextureNum(1);
        v8 = njGetTextureNum();
        njProjectScreen(0, (v4 + 132), ((u8 *)vAB0));
        v670.w = 0;
        while ((s32)v670.w < 64) {
            M(f32, ((v670.w * 48) + v30), 0x8) = M(f32, (((v670.w * 48) + v30) + 24), 0x8) = 0.33333334f;
            M(s32, ((v670.w * 48) + v30), 0xc) = 0;
            M(f32, (((v670.w * 48) + v30) + 24), 0xc) = 1.0f;
            M(f32, ((v670.w * 48) + v30), 0x10) = M(f32, (((v670.w * 48) + v30) + 24), 0x10) = (((f32)v670.w) * 0.125f);
            v670.w = (v670.w + 1);
        }
        v670.w = 0;
        while (v670.w < 9) {
            vAA4 = 0.0f;
            vAC0 = 0;
            while (vAC0 < 64) {
                vAC4.w = 0xffffffff;
                if (vAA4 < M(f32, vAA0.w, 0x4)) {
                    vAC4.sb[3] = ((s32)((((M(f32, v4, 0x74) * 192.0f) * M(f32, v4, 0x78)) * *(f32 *)vAA0.w) * (vAA4 / M(f32, vAA0.w, 0x4))));
                } else {
                    vAC4.sb[3] = ((s32)((((M(f32, v4, 0x74) * 192.0f) * M(f32, v4, 0x78)) * *(f32 *)vAA0.w) * ((3.1e+02f - vAA4) / (3.1e+02f - M(f32, vAA0.w, 0x4)))));
                }
                M(s32, ((vAC0 * 48) + v30), 0x14) = M(s32, (((vAC0 * 48) + v30) + 24), 0x14) = vAC4.w;
                *(f32 *)((vAC0 * 48) + v30) = (vAB0[0] + (njSin(((M(s32, vAA0.w, 0x8)) + (M(s32, vAA0.w, 0xc)))) * (vAA4 + 5e+01f)));
                M(f32, ((vAC0 * 48) + v30), 0x4) = (vAB0[1] + (njCos(((M(s32, vAA0.w, 0x8)) + (M(s32, vAA0.w, 0xc)))) * (vAA4 + 5e+01f)));
                *(f32 *)(((vAC0 * 48) + v30) + 24) = (vAB0[0] + (njSin(M(s32, vAA0.w, 0x8)) * (vAA4 + 5e+01f)));
                M(f32, (((vAC0 * 48) + v30) + 24), 0x4) = (vAB0[1] + (njCos(M(s32, vAA0.w, 0x8)) * (vAA4 + 5e+01f)));
                vAA4 = (vAA4 + 4.84375f);
                vAC0 = (vAC0 + 1);
            }
            njDrawTexture(v30, 128, v8, 1);
            v670.w = (v670.w + 1);
            vAA0.w = (vAA0.w + 16);
        }
        memFree(v30);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
