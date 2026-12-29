#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01562A08(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20;
    f32 v24;
    f32 v28;
    s32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    s32 v3C;
    v3C = -0x1000000;
    v2C = -0x1000000;
    *(s32 *)&v10[3] = -0x1000000;
    njDrawPolygon3DExStart(0);
    v4 = 0;
    while (v4 < 128) {
        if (-8e+01f < M(f32, a0, 0x4)) {
            njPushMatrixEx();
            njUnitMatrix(0);
            njRotateXYZ(0, M(s32, a0, 0x3c), M(s32, a0, 0x38), 0);
            njCalcPoint(0, (a0 + 12), ((u8 *)v10));
            njCalcPoint(0, (a0 + 24), (((u8 *)v10) + 16));
            njCalcPoint(0, (a0 + 36), (((u8 *)v10) + 32));
            v10[0] = (v10[0] + *(f32 *)a0);
            v20 = (v20 + *(f32 *)a0);
            v30 = (v30 + *(f32 *)a0);
            v10[1] = (v10[1] + M(f32, a0, 0x4));
            v24 = (v24 + M(f32, a0, 0x4));
            v34 = (v34 + M(f32, a0, 0x4));
            v10[2] = (v10[2] + M(f32, a0, 0x8));
            v28 = (v28 + M(f32, a0, 0x8));
            v38 = (v38 + M(f32, a0, 0x8));
            njPopMatrixEx();
            njDrawPolygon3DExSetData(((u8 *)v10), 3);
        }
        v4 = (v4 + 1);
        a0 = (a0 + 64);
    }
    njDrawPolygon3DExEnd();
}
