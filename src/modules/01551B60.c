#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_001006DC[];
extern u8 btlCameraShotPtr[];

void func_01551B60(s32 a0, s32 a1, f32 a2, f32 a3) {
    f32 v10;
    f32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    u8 v30[0x30];
    f32 *v60;
    union { s32 w; f32 *p; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v64;
    s32 pad68;
    s32 pad6C;
    f32 v70[4];
    s32 pad80;
    f32 v84;
    s32 pad88;
    s32 pad8C;
    f32 v90;
    s32 pad94;
    s32 pad98;
    s32 pad9C;
    s32 vA0[4];
    f32 vB0[4];
    v60 = (f32 *)a0;
    v64.p = (f32 *)v30;
    *v64.p++ = *v60++;
    *v64.p++ = *v60++;
    *v64.p++ = *v60;
    v60 = (f32 *)(a0 + 28);
    *v64.p++ = *v60++;
    *v64.p++ = *v60++;
    *v64.p++ = *v60;
    v60 = (f32 *)(a0 + 56);
    *v64.p++ = *v60++;
    *v64.p++ = *v60++;
    *v64.p++ = *v60;
    njProjectScreen(0, ((u8 *)v30), ((u8 *)v70));
    njProjectScreen(0, (((u8 *)v30) + 12), (((u8 *)v70) + 12));
    njProjectScreen(0, (((u8 *)v30) + 24), (((u8 *)v70) + 24));
    v70[2] = v84 = v90 = 0.0f;
    (*(s32 (**)(s32, s32))D_001006DC)(((u8 *)v70), ((u8 *)v20));
    if (0.0f <= v20[2]) {
        v10 = 0;
    } else {
        v10 = 1.0f;
    }
    (*(s32 (**)(s32, s32))D_001006DC)(((u8 *)v30), ((u8 *)v20));
    njUnitVector(((u8 *)v20));
    njPushMatrixEx();
    njUnitMatrix(0);
    vB0[0] = (M(f32, *(s32 *)btlCameraShotPtr, 0x14) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
    vB0[1] = (M(f32, *(s32 *)btlCameraShotPtr, 0x18) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
    vB0[2] = (M(f32, *(s32 *)btlCameraShotPtr, 0x1c) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
    njUnitVector(((u8 *)vB0));
    *(Block12 *)((u8 *)vA0) = *(Block12 *)a1;
    njUnitVector(((u8 *)vA0));
    v14 = njInnerProduct(((u8 *)vA0), ((u8 *)v20));
    njRotate(0, ((u8 *)v20), 0x8000);
    v14 = (-v14);
    if (v14 <= 0.0f) {
        v10 = v14 = 0.0f;
    } else if (0.0f < v10) {
        njCalcVector(0, a1, ((u8 *)vA0));
        njUnitVector(((u8 *)vA0));
        v10 = njInnerProduct(((u8 *)vA0), ((u8 *)vB0));
        if (v10 < 0.0f) {
            v10 = 0.0f;
        }
    }
    M(f32, a0, 0xc) = M(f32, (a0 + 28), 0xc) = (njInnerProduct(((u8 *)v20), ((u8 *)vB0)) + 1.0f);
    M(f32, (a0 + 56), 0xc) = (M(f32, a0, 0xc) * 1.5f);
    njPopMatrixEx();
    if (a3 <= 1.0f) {
        v64.sb[3] = ((((((1.0f - v10) * (1.0f - a3)) + v10) * 128.0f) + 112.0f) * a2);
        v64.sb[2] = v64.sb[1] = v64.sb[0] = (((v14 * 192.0f) + 62.0f) * a3);
        M(s32, a0, 0x14) = M(s32, (a0 + 28), 0x14) = M(s32, (a0 + 56), 0x14) = v64.w;
        v64.sb[2] = v64.sb[1] = v64.sb[0] = ((v10 * 1.6e+02f) * a3);
    } else {
        v64.sb[3] = ((((((1.0f - v10) * (a3 - 1.0f)) + v10) * 128.0f) + 112.0f) * a2);
        v64.sb[2] = v64.sb[1] = v64.sb[0] = ((v14 * 192.0f) + 62.0f);
        M(s32, a0, 0x14) = M(s32, (a0 + 28), 0x14) = M(s32, (a0 + 56), 0x14) = v64.w;
        v64.sb[2] = v64.sb[1] = v64.sb[0] = ((((1.0f - v10) * (a3 - 1.0f)) + v10) * 1.6e+02f);
    }
    M(s32, a0, 0x18) = M(s32, (a0 + 28), 0x18) = M(s32, (a0 + 56), 0x18) = v64.w;
    njDrawTexture3DHExSetData(a0, 3);
}
