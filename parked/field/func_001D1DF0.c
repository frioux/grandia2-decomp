/* Score 1370: the collision loops; register use differs. */
#include "common.h"
#include "field_evtarea.h"
#include "slots.h"

typedef f32 Vec4[4];
extern Vec4 *gFieldWorkBuffer;
extern Vec4 D_00238B90[8];
extern void MtxTranslate(f32 x, f32 y, f32 z);
extern void MtxRotateVec(s32 *rot);
extern void MtxScaleV(f32 *scale);
extern void MtxTransformFull(f32 *v, f32 *out);
extern EvtArea *D_00246D84;

s32 func_001D1DF0(f32 *at, EvtArea *area) {
    f32 v[4];
    Vec4 *points = gFieldWorkBuffer;
    s32 flag;
    f32 *out = points[0];
    s32 turned;
    f32 *p;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 i;
    s32 j;
    s32 n;
    s32 hit;

    flag = (s8) area->flags;
    (*(void (**)(void))njPushMatrixExSlot)();
    njUnitMatrix(0);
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
    p = at;
    x += *p++;
    MtxTranslate(x, y + p[0], z + p[1]);
    if (turned) {
        MtxRotateVec(area->rot);
    }
    MtxScaleV(area->scale);
    sx = area->shapeData.box[0] * 0.5f - 20.0f;
    sy = area->shapeData.box[1] * 0.5f - 20.0f;
    sz = area->shapeData.box[2] * 0.5f - 20.0f;
    for (i = 0; i < 8; i++) {
        v[3] = 1.0f;
        p = D_00238B90[i];
        v[0] = *p++;
        v[2] = p[1];
        v[1] = p[0];
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            v[0] += area->ofs[0];
            do {
                v[1] += area->ofs[1];
            } while (0);
            v[2] += area->ofs[2];
        }
        MtxTransformFull(v, out);
        out += 4;
    }
    n = EvtAreaGetCount();
    hit = 0;
    out = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            EvtArea *t = EvtAreaGet(j);
                if (t->target == 2 && t != D_00246D84) {
                    if (EvtAreaHitTest(out, t, 18.0f) != 0) {
                        hit = 1;
                        break;
                    }
                }
        }
        out += 4;
    }
    njPopMatrixEx();
    return hit;
}
