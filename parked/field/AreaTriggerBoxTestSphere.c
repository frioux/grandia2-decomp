/* Score 150: only register choices differ. The 1.0 should rank above sx, sy and sz, and `out` stepped above `i` (an exact tie here). */
#include "common.h"
#include "field_evtarea.h"
#include "slots.h"
#undef njUnitMatrixFn
#define njUnitMatrixFn ((s32 (*)(s32))*(s32 *)njUnitMatrixSlot)

typedef f32 Vec4[4];
extern Vec4 *gFieldWorkBuffer;
extern Vec4 D_00238B10[8];
extern void MtxTranslate(f32 x, f32 y, f32 z);
extern void MtxRotateVec(s32 *rot);
extern void MtxScaleV(f32 *scale);
extern void MtxTransformFull(f32 *v, f32 *out);
extern EvtArea *D_00246D84;
extern void MapHtaHitArea(f32 *point, void *arg1, EvtArea *thing, f32 radius);

s32 AreaTriggerBoxTestSphere(void *arg0, EvtArea *area) {
    f32 v[4];
    Vec4 *points = gFieldWorkBuffer;
    s32 flag = (s8) area->flags;
    f32 *out = points[0];
    s32 turned;
    f32 *p;
    f32 *q;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 i;
    s32 j;
    s32 n;
    s32 k;

    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    (*(void (**)(s32))njUnitMatrixSlot)(0);
    turned = 0;
    if (flag & 4) {
        turned = 1;
    }
    x = area->pos[0];
    y = area->pos[1];
    z = area->pos[2];
    if (area->link != 0) {
        x += area->link->pos[0];
        y += area->link->pos[1];
        z += area->link->pos[2];
    }
    MtxTranslate(x, y, z);
    if (turned) {
        MtxRotateVec(area->rot);
    }
    MtxScaleV(area->scale);
    sx = area->shapeData.box[0] * 0.5f - 20.0f;
    sy = area->shapeData.box[1] * 0.5f - 20.0f;
    sz = area->shapeData.box[2] * 0.5f - 20.0f;
    for (i = 0; i < 8; i++, out += 4) {
        p = D_00238B10[i];
        v[0] = *p++;
        v[1] = *p++;
        v[2] = *p++;
        v[3] = 1.0f;
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            p = area->ofs;
            v[0] += *p++;
            v[1] += *p++;
            v[2] += *p++;
        }
        MtxTransformFull(v, out);
    }
    n = EvtAreaGetCount();
    out = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            area = EvtAreaGet(j);
            if (area->target == 2 && area != D_00246D84) {
                MapHtaHitArea(out, arg0, area, 18.0f);
            }
        }
        out += 4;
    }
    njPopMatrixEx();
    return 0;
}
