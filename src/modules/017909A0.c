#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void func_017909A0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    struct { f32 x, y, z; s32 c; } a[66];
    s32 v430;
    s32 pad434;
    s32 pad438;
    s32 pad43C;
    struct { f32 x, y, z, u, v; s32 c; } p[66];
    f32 vA70[4];
    s32 vA80;
    f32 vA84;
    f32 vA88;
    f32 vA8C;
    f32 vA90;
    s32 padA94;
    s32 padA98;
    s32 padA9C;
    f32 vAA0[4];
    f32 vAB0;
    v4 = M(s32, a0, 0x14);
    if (M(s32, v4, 0x48) > 0) {
        v8 = (v4 + 72);
        njFogDisable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        if (*(s32 *)v8 == 1) {
            njDrawPolygon3DExStart(1);
            v430 = 0;
            while (v430 < 33) {
                a[(v430 * 2)].c = ((((u32)((1.0f - (((f32)(M(s32, v8, 0x4))) / 16.0f)) * 4.27819e+09f)) & (-0x1000000)) + 0xffffff);
                a[((v430 * 2) + 1)].c = 0xffffff;
                a[(v430 * 2)].x = (M(f32, v8, 0x8) + ((M(f32, v8, 0x14) * 4.0f) * njSin(((v430 * 0x800) + (M(s32, v8, 0x1c))))));
                a[(v430 * 2)].z = (M(f32, v8, 0x10) + ((M(f32, v8, 0x14) * 4.0f) * njCos(((v430 * 0x800) + (M(s32, v8, 0x1c))))));
                a[((v430 * 2) + 1)].x = (M(f32, v8, 0x8) + ((M(f32, v8, 0x14) * 3.0f) * njSin(((v430 * 0x800) + (M(s32, v8, 0x1c))))));
                a[((v430 * 2) + 1)].z = (M(f32, v8, 0x10) + ((M(f32, v8, 0x14) * 3.0f) * njCos(((v430 * 0x800) + (M(s32, v8, 0x1c))))));
                a[(v430 * 2)].y = a[((v430 * 2) + 1)].y = 0.1f;
                v430 = (v430 + 1);
            }
            njDrawPolygon3DExSetData(((u8 *)a), 66);
            njDrawPolygon3DExEnd();
        }
        njSetTexture((v4 + 12));
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        vA70[0] = (M(f32, *(s32 *)btlCameraShotPtr, 0x14) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
        vA70[1] = (M(f32, *(s32 *)btlCameraShotPtr, 0x18) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
        vA70[2] = (M(f32, *(s32 *)btlCameraShotPtr, 0x1c) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
        njUnitVector(((u8 *)vA70));
        v430 = 0;
        while (v430 < 33) {
            p[(v430 * 2)].u = p[((v430 * 2) + 1)].u = (((f32)v430) * 0.15625f);
            v430 = (v430 + 1);
        }
        v430 = 0;
        while (v430 < 8) {
            p[0].v = (1.01f - (((f32)v430) * 0.125f));
            p[1].v = (1.01f - (((f32)(v430 + 1)) * 0.125f));
            vA80 = 1;
            while (vA80 < 33) {
                p[(vA80 * 2)].v = p[0].v;
                p[((vA80 * 2) + 1)].v = p[1].v;
                vA80 = (vA80 + 1);
            }
            vA84 = (njCos(((s32)(((f32)(v430 * 0x800)) * M(f32, v8, 0x18)))) * M(f32, v8, 0x14));
            vA88 = (njSin(((s32)(((f32)(v430 * 0x800)) * M(f32, v8, 0x18)))) * M(f32, v8, 0x14));
            vA8C = (njCos(((s32)(((f32)((v430 + 1) * 0x800)) * M(f32, v8, 0x18)))) * M(f32, v8, 0x14));
            vA90 = (njSin(((s32)(((f32)((v430 + 1) * 0x800)) * M(f32, v8, 0x18)))) * M(f32, v8, 0x14));
            vA80 = 0;
            while (vA80 < 33) {
                vAA0[0] = (vA84 * njSin(((vA80 * 0x800) + (M(s32, v8, 0x1c)))));
                vAA0[1] = vA88;
                vAA0[2] = (vA84 * njCos(((vA80 * 0x800) + (M(s32, v8, 0x1c)))));
                p[(vA80 * 2)].x = (M(f32, v8, 0x8) + vAA0[0]);
                p[(vA80 * 2)].y = vA88;
                p[(vA80 * 2)].z = (M(f32, v8, 0x10) + vAA0[2]);
                njUnitVector(((u8 *)vAA0));
                vAB0 = (1.0f - __builtin_fabsf(njInnerProduct(((u8 *)vAA0), ((u8 *)vA70))));
                p[(vA80 * 2)].c = ((((u32)((M(f32, v8, 0x18) * 4.27819e+09f) * vAB0)) & (-0x1000000)) + 0xffffff);
                vAA0[0] = (vA8C * njSin(((vA80 * 0x800) + (M(s32, v8, 0x1c)))));
                vAA0[1] = vA90;
                vAA0[2] = (vA8C * njCos(((vA80 * 0x800) + (M(s32, v8, 0x1c)))));
                p[((vA80 * 2) + 1)].x = (M(f32, v8, 0x8) + vAA0[0]);
                p[((vA80 * 2) + 1)].y = vA90;
                p[((vA80 * 2) + 1)].z = (M(f32, v8, 0x10) + vAA0[2]);
                njUnitVector(((u8 *)vAA0));
                vAB0 = (1.0f - __builtin_fabsf(njInnerProduct(((u8 *)vAA0), ((u8 *)vA70))));
                p[((vA80 * 2) + 1)].c = ((((u32)((M(f32, v8, 0x18) * 4.27819e+09f) * vAB0)) & (-0x1000000)) + 0xffffff);
                vA80 = (vA80 + 1);
            }
            njDrawTexture3DExSetData(((u8 *)p), 66);
            v430 = (v430 + 1);
        }
        njDrawTexture3DExEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
