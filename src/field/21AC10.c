#include "common.h"
#include "slots.h"

extern f32 D_00249480[4];
extern s32 D_00239E0C;
extern u8 *D_0023AF50;
extern void MtxTransformFull(f32 *, f32 *);
extern void FieldNodeTranslate(f32 *);
extern void func_002146B0(s32, s32, s32);
extern void FieldNodeScale(u8 *);
#pragma cc 991111-01

void func_0021AC10(s32 flat) {
    f32 *v = D_00249480;
    f32 x;
    f32 y;
    f32 z;
    s32 yaw;
    s32 pitch;

    njPushMatrixEx();
    D_00249480[0] = 0.0f;
    v[3] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    MtxTransformFull(v, v);
    njUnitMatrix(0);
    FieldNodeTranslate(v);
    x = D_00249480[0];
    y = v[1];
    z = v[2];
    func_002146B0(0x8000, 0, 0);
    if (flat != 0) {
        yaw = asinf(-x / sqrtf(x * x + z * z)) * 65536.0 / 6.283184;
        func_002146B0(D_00239E0C, 0, 0);
        func_002146B0(0, yaw, 0);
    } else {
        yaw = asinf(-x / sqrtf(x * x + z * z)) * 65536.0 / 6.283184;
        pitch = asinf(y / sqrtf(x * x + y * y + z * z)) * 65536.0 / 6.283184;
        func_002146B0(-pitch, 0, 0);
        func_002146B0(0, yaw, 0);
    }
    FieldNodeScale(D_0023AF50 + 0x24);
}
