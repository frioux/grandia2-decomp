/* Score 1211: the collision loops; register use differs. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Parent1D1B78;

typedef struct {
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
    u8 pad50[4];
    f32 size[3];
} Box1D1B78;

typedef struct {
    u8 pad0[5];
    s8 kind;
} Thing1D1B78;
typedef f32 Vec1D1B78[4];
extern Vec1D1B78 *gFieldWorkBuffer;
extern Vec1D1B78 D_00238B90[8];
extern void MtxTranslate(f32 x, f32 y, f32 z);
extern void MtxRotateVec(u8 *rot);
extern void MtxScaleV(u8 *angle);
extern void MtxTransformFull(f32 *v, f32 *out);
extern Thing1D1B78 *D_00246D84;
extern s32 EvtAreaGetCount(void);
extern Thing1D1B78 *EvtAreaGet(s32 index);
extern s32 func_001E1200(f32 *point, Thing1D1B78 *thing, f32 radius);

s32 func_001D1DF0(f32 *at, Box1D1B78 *box) {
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
    s32 hit;
    (*(void (**)(void))njPushMatrixExSlot)();
    (*(s32 (**)(s32))njUnitMatrixSlot)(0);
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
    p = at;
    x += *(p++);
    MtxTranslate(x, y + p[0], z + p[1]);
    if (turned) {
        MtxRotateVec(box->rot);
    }
    MtxScaleV(box->angle);
    sx = (box->size[0] * 0.5f) - 20.0f;
    sy = (box->size[1] * 0.5f) - 20.0f;
    sz = (box->size[2] * 0.5f) - 20.0f;
    for (i = 0; i < 8; i++) {
        v[3] = 1.0f;
        p = D_00238B90[i];
        v[0] = *(p++);
        v[1] = p[0];
        do {
        }
        while (0);
        v[2] = p[1];
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
        if (turned) {
            v[0] += box->offset[0];
            do {
                v[1] += box->offset[1];
            }
            while (0);
            v[2] += box->offset[2];
        }
        MtxTransformFull(v, out);
        out += 4;
    }
    n = EvtAreaGetCount();
    hit = 0;
    out = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            Thing1D1B78 *t = EvtAreaGet(j);
            if ((t->kind == 2) && (t != D_00246D84)) {
                if (func_001E1200(out, t, 18.0f) != 0) {
                    hit = 1;
                    break;
                }
            }
        }
        do {
            out += 4;
        }
        while (0);
    }
    njPopMatrixEx();
    return hit;
}
