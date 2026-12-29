/* Score 1200: the collision loops; register use differs. */
#include "common.h"
#include "slots.h"
#undef njUnitMatrixFn
#define njUnitMatrixFn ((s32 (*)(s32))*(s32 *)njUnitMatrixSlot)

typedef struct  {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Parent1D1B78;
typedef struct  {
    u8 pad0[7];
    s8 flags;
    u8 pad8[4];
    Parent1D1B78 *parent;
    u8 pad10[4];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 offset[3];
    u8 rot[0xC];
    u8 angle[0xC];
    f32 size[3];
} Box1D1B78;
typedef struct  {
    u8 pad0[5];
    s8 kind;
} Thing1D1B78;
typedef f32 Vec1D1B78[4];
extern Vec1D1B78 *gFieldWorkBuffer;
extern Vec1D1B78 D_00238B10[8];
extern void MtxTranslate(f32 x, f32 y, f32 z);
extern void MtxRotateVec(u8 *rot);
extern void MtxScaleV(u8 *angle);
extern void MtxTransformFull(f32 *v, f32 *out);
extern Thing1D1B78 *D_00246D84;
extern s32 EvtAreaGetCount(void);
extern Thing1D1B78 *EvtAreaGet(s32 index);
extern void MapHtaHitArea(f32 *point, void *arg1, Thing1D1B78 *thing, f32 radius);

s32 AreaTriggerBoxTestSphere(void *arg0, Box1D1B78 *box) {
    f32 v[4];
    Vec1D1B78 *points = gFieldWorkBuffer;
    s32 flag = box->flags;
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

    (*(void (**)(void))njPushMatrixExSlot)();
    njUnitMatrixFn(0);
    turned = 0;
    if (flag & 4) {
        turned = 1;
    }
    x = box->x;
    y = box->y;
    z = box->z;
    if (box->parent != 0) {
        x += box->parent->x;
        y += box->parent->y;
        z += box->parent->z;
    }
    MtxTranslate(x, y, z);
    if (turned) {
        MtxRotateVec(box->rot);
    }
    MtxScaleV(box->angle);
    sy = box->size[1] * 0.5f - 20.0f;
    sz = box->size[2] * 0.5f - 20.0f;
    sx = box->size[0] * 0.5f - 20.0f;
    for (i = 0; i < 8; i++) {
        v[3] = 1.0f;
        p = D_00238B10[i];
        v[0] = *p++;
        v[2] = p[1];
        v[1] = p[0];
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            v[0] += box->offset[0];
            do {
                v[1] += box->offset[1];
            } while (0);
            v[2] += box->offset[2];
        }
        MtxTransformFull(v, points[i]);
    }
    n = EvtAreaGetCount();
    out = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            Thing1D1B78 *t = EvtAreaGet(j);
                if (t->kind == 2 && t != D_00246D84) {
                    MapHtaHitArea(out, arg0, t, 18.0f);
                }
        }
        out += 4;
    }
    njPopMatrixEx();
    return 0;
}
