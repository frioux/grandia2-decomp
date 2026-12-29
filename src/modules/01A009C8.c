#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

#define v10 ((u8 *)&verts + 0)
#define v14 ((u8 *)&verts + 4)
#define v18 ((u8 *)&verts + 8)
#define v1C ((u8 *)&verts + 12)
#define v20 ((u8 *)&verts + 16)
#define v24 ((u8 *)&verts + 20)
#define v28 ((u8 *)&verts + 24)

#define v7B0 (*(f32 *)((u8 *)quad + 0))
#define v7B4 (*(f32 *)((u8 *)quad + 4))
#define v7B8 ((u8 *)quad + 8)
#define v7BC (*(f32 *)((u8 *)quad + 12))
#define v7C0 (*(f32 *)((u8 *)quad + 16))
#define v7C4 ((u8 *)quad + 20)
#define v7C8 (*(f32 *)((u8 *)quad + 24))
#define v7CC (*(f32 *)((u8 *)quad + 28))
#define v7D4 (*(f32 *)((u8 *)quad + 36))
#define v7D8 (*(f32 *)((u8 *)quad + 40))
#define v7E0 (*(f32 *)((u8 *)quad + 48))
#define v7E4 (*(f32 *)((u8 *)quad + 52))
#define v7EC (*(f32 *)((u8 *)quad + 60))
#define v7F0 (*(f32 *)((u8 *)quad + 64))
#define v7F8 (*(f32 *)((u8 *)quad + 72))
#define v7FC (*(f32 *)((u8 *)quad + 76))
#define v804 (*(f32 *)((u8 *)quad + 84))
#define v808 (*(f32 *)((u8 *)quad + 88))
#define v810 ((f32 *)((u8 *)quad2 + 0))
#define v820 (*(f32 *)((u8 *)quad2 + 16))
#define v824 (*(s32 *)((u8 *)quad2 + 20))
#define v828 (*(f32 *)((u8 *)quad2 + 24))
#define v82C (*(f32 *)((u8 *)quad2 + 28))
#define v830 (*(f32 *)((u8 *)quad2 + 32))
#define v834 (*(f32 *)((u8 *)quad2 + 36))
#define v838 (*(f32 *)((u8 *)quad2 + 40))
#define v83C (*(s32 *)((u8 *)quad2 + 44))
#define v840 (*(f32 *)((u8 *)quad2 + 48))
#define v844 (*(f32 *)((u8 *)quad2 + 52))
#define v848 (*(f32 *)((u8 *)quad2 + 56))
#define v84C (*(f32 *)((u8 *)quad2 + 60))
#define v850 (*(f32 *)((u8 *)quad2 + 64))
#define v854 (*(s32 *)((u8 *)quad2 + 68))
#define v858 (*(f32 *)((u8 *)quad2 + 72))
#define v85C (*(f32 *)((u8 *)quad2 + 76))
#define v860 (*(f32 *)((u8 *)quad2 + 80))
#define v864 (*(f32 *)((u8 *)quad2 + 84))
#define v868 (*(f32 *)((u8 *)quad2 + 88))
#define v86C (*(s32 *)((u8 *)quad2 + 92))

void BtlMod19FUnit5AttackOtherDraw(s32 a0) {
    s32 v4;
    s32 v8;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } vC;
    union {
        struct { union { u32 w; f32 f; } a[7]; } v[66];
        struct { union { u32 w; f32 f; } a[14]; } p[33];
    } verts;
    s32 v750[4];
    f32 v760[4];
    f32 v770;
    f32 v780[4];
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v790;
    f32 v7A0[4];
    union { u32 w; f32 f; } quad[4][6];
    union { u32 w; f32 f; } quad2[4][6];
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v870;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 8));
    if (0.0f < M(f32, v4, 0x34)) {
        njSetTextureNum(0);
        njDrawTexture3DHExStart(1);
        njPushMatrixEx();
        v8 = UnitPartPosition(*(s32 *)a0, 30);
        njTranslate(0, *(f32 *)v8, M(f32, v8, 0x4), M(f32, v8, 0x8));
        njRotateY(0, M(s32, a0, 0xa8));
        vC.w = (v4 + 52);
        v760[0] = (M(f32, *(s32 *)btlCameraShotPtr, 0x14) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
        v760[1] = (M(f32, *(s32 *)btlCameraShotPtr, 0x18) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
        v760[2] = (M(f32, *(s32 *)btlCameraShotPtr, 0x1c) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
        njPushMatrixEx();
        njUnitMatrix(0);
        njRotateY(0, (-(M(s32, a0, 0xa8))));
        njCalcVector(0, ((u8 *)v760), ((u8 *)v750));
        njPopMatrixEx();
        v750[2] = 0;
        njUnitVector(((u8 *)v750));
        v8 = 0;
        while (v8 < 33) {
            verts.p[v8].a[3].f = verts.v[((v8 * 2) + 1)].a[3].f = ((((f32)v8) / 10.666667f) + M(f32, vC.w, 0x18));
            verts.p[v8].a[4].f = M(f32, vC.w, 0x1c);
            verts.v[((v8 * 2) + 1)].a[4].f = (M(f32, vC.w, 0x1c) + 1.0f);
            verts.p[v8].a[6].w = 0x808080;
            verts.v[((v8 * 2) + 1)].a[6].w = 0;
            v780[0] = njSin((v8 * 0x800));
            v780[1] = njCos((v8 * 0x800));
            *(s32 *)&v780[2] = 0;
            verts.v[((v8 * 2) + 1)].a[0].f = ((v780[0] * M(f32, vC.w, 0xc)) * M(f32, vC.w, 0x14));
            verts.v[((v8 * 2) + 1)].a[1].f = ((v780[1] * M(f32, vC.w, 0xc)) * M(f32, vC.w, 0x14));
            v770 = __builtin_fabsf(njInnerProduct(((u8 *)v780), ((u8 *)v750)));
            v770 = (v770 * 1.25f);
            if (1.0f <= v770) {
                v770 = 1.0f;
            } else {
                v770 = (v770 * ((((v770 * v770) * v770) * v770) * v770));
            }
            v790.w = 0xffffff;
            v790.sb[3] = ((s32)(*(f32 *)vC.w * 255.0f));
            verts.p[v8].a[5].w = v790.w;
            v790.sb[3] = ((s32)((*(f32 *)vC.w * 255.0f) * v770));
            verts.v[((v8 * 2) + 1)].a[5].w = v790.w;
            verts.p[v8].a[0].w = 0;
            verts.p[v8].a[1].w = 0;
            verts.p[v8].a[2].w = 0;
            verts.v[((v8 * 2) + 1)].a[2].f = 4e+02f;
            v8 = (v8 + 1);
        }
        njDrawTexture3DHExSetData(((u8 *)v10), 66);
        v8 = 0;
        while (v8 < 33) {
            verts.p[v8].a[6].w = 0;
            verts.p[v8].a[5].w = verts.v[((v8 * 2) + 1)].a[5].w;
            verts.p[v8].a[0].f = verts.v[((v8 * 2) + 1)].a[0].f;
            verts.p[v8].a[1].f = verts.v[((v8 * 2) + 1)].a[1].f;
            verts.p[v8].a[2].f = verts.v[((v8 * 2) + 1)].a[2].f;
            verts.v[((v8 * 2) + 1)].a[0].f = ((njSin((v8 * 0x800)) * M(f32, vC.w, 0x10)) * M(f32, vC.w, 0x14));
            verts.v[((v8 * 2) + 1)].a[1].f = ((njCos((v8 * 0x800)) * M(f32, vC.w, 0x10)) * M(f32, vC.w, 0x14));
            verts.v[((v8 * 2) + 1)].a[2].f = 3e+03f;
            v8 = (v8 + 1);
        }
        njDrawTexture3DHExSetData(((u8 *)v10), 66);
        njPopMatrixEx();
        njDrawTexture3DHExEnd();
    }
    if (0.0f < M(f32, v4, 0x5c)) {
        njProjectScreen(0, UnitPartPosition(*(s32 *)a0, 30), ((u8 *)v7A0));
        njSetTextureNum(2);
        v790.w = (v4 + 92);
        vC.w = 0xffffffff;
        vC.sb[3] = ((s32)((*(f32 *)v790.w * 1.6e+02f) * M(f32, v790.w, 0x4)));
        v8 = 0;
        while (v8 < 4) {
            quad[v8][5].w = vC.w;
            quad[v8][2].f = 0.33333334f;
            v8 = (v8 + 1);
        }
        v7BC = v7D4 = v7C0 = v7F0 = 0.0f;
        v7EC = v804 = v7D8 = v808 = 1.0f;
        v7B0 = v7C8 = (v7A0[0] - ((*(f32 *)v790.w * 7e+02f) * M(f32, v790.w, 0x4)));
        v7E0 = v7F8 = (((*(f32 *)v790.w * 7e+02f) * M(f32, v790.w, 0x4)) + v7A0[0]);
        v7B4 = v7E4 = (v7A0[1] - ((*(f32 *)v790.w * 7e+02f) * M(f32, v790.w, 0x4)));
        v7CC = v7FC = (((*(f32 *)v790.w * 7e+02f) * M(f32, v790.w, 0x4)) + v7A0[1]);
        njDrawTexture(((u8 *)&v7B0), 4, njGetTextureNum(), 1);
        njSetTextureNum(1);
        v790.w = (v4 + 100);
        vC.w = njGetTextureNum();
        v810[2] = v830 = v848 = v860 = 0.33333334f;
        v810[3] = v84C = 0.0f;
        v820 = v838 = 0.0f;
        v834 = v864 = 0.25f;
        v850 = v868 = 1.0f;
        v8 = 0;
        for (; v8 < 16; v8 = (v8 + 1), v790.w = (v790.w + 32)) {
            if (*(s32 *)v790.w <= 0) continue;
            v870.w = 0xffffffff;
            v870.sb[3] = ((s32)(M(f32, v790.w, 0x4) * 2.4e+02f));
            v824 = v83C = v854 = v86C = v870.w;
            v810[0] = (v7A0[0] + ((njSin(((M(s32, v790.w, 0x18)) + (M(s32, v790.w, 0x1c)))) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x10)));
            v810[1] = (v7A0[1] + ((njCos(((M(s32, v790.w, 0x18)) + (M(s32, v790.w, 0x1c)))) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x10)));
            v840 = (v7A0[0] + ((njSin(((M(s32, v790.w, 0x18)) + (M(s32, v790.w, 0x1c)))) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x14)));
            v844 = (v7A0[1] + ((njCos(((M(s32, v790.w, 0x18)) + (M(s32, v790.w, 0x1c)))) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x14)));
            v828 = (v7A0[0] + ((njSin(M(s32, v790.w, 0x18)) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x10)));
            v82C = (v7A0[1] + ((njCos(M(s32, v790.w, 0x18)) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x10)));
            v858 = (v7A0[0] + ((njSin(M(s32, v790.w, 0x18)) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x14)));
            v85C = (v7A0[1] + ((njCos(M(s32, v790.w, 0x18)) * M(f32, v790.w, 0xc)) * M(f32, v790.w, 0x14)));
            njDrawTexture(((u8 *)&v810[0]), 4, vC.w, 1);
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
