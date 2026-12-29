#include "common.h"
#include "slots.h"

extern f32 gModelBillboardPos[4];
extern s32 gCamAnglePitch;
extern u8 *gFieldNodeCurrent;
extern void MtxTransformFull(f32 *, f32 *);
extern void MtxTranslateVec(f32 *);
extern void MtxRotate(s32, s32, s32);
extern void MtxScaleV(u8 *);
#pragma cc 991111-01

void ModelApplyBillboard(s32 flat) {
    f32 *v = gModelBillboardPos;
    f32 x;
    f32 y;
    f32 z;
    s32 yaw;
    s32 pitch;

    njPushMatrixEx();
    gModelBillboardPos[0] = 0.0f;
    v[3] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    MtxTransformFull(v, v);
    njUnitMatrix(0);
    MtxTranslateVec(v);
    x = gModelBillboardPos[0];
    y = v[1];
    z = v[2];
    MtxRotate(0x8000, 0, 0);
    if (flat != 0) {
        yaw = asinf(-x / sqrtf(x * x + z * z)) * 65536.0 / 6.283184;
        MtxRotate(gCamAnglePitch, 0, 0);
        MtxRotate(0, yaw, 0);
    } else {
        yaw = asinf(-x / sqrtf(x * x + z * z)) * 65536.0 / 6.283184;
        pitch = asinf(y / sqrtf(x * x + y * y + z * z)) * 65536.0 / 6.283184;
        MtxRotate(-pitch, 0, 0);
        MtxRotate(0, yaw, 0);
    }
    MtxScaleV(gFieldNodeCurrent + 0x24);
}
