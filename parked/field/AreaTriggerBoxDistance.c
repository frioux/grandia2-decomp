/* Score 95: the hoisted &w outranks hits (s2, s3 swapped), and the y and z terms of the distance swap f1 and f2. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Parent1D15A8;
typedef struct  {
    u8 pad0[7];
    s8 flags;
    u8 pad8[4];
    Parent1D15A8 *parent;
    u8 pad10[4];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 offset[3];
    u8 rot[0xC];
    f32 scale[3];
    u8 pad50[4];
    f32 size[3];
} Box1D15A8;
extern f32 D_00238AA8[6][4];
extern void MtxTranslateVec(f32 *v);
extern void MtxRotateVec(u8 *rot);
extern void MtxTransformFull(f32 *v, f32 *out);

f32 AreaTriggerBoxDistance(f32 *at, Box1D15A8 *box, f32 reach) {
    f32 py;
    f32 v[4];
    f32 w[4];
    f32 new_var;
    f32 c[4];
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 px;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 pz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
    f32 *p;
    f32 unused[4];
    s32 flags = box->flags;
    s32 i;
    s32 hits;
    s32 turned;
    f32 r = 1.0f;
    turned = 1;
    if (!(flags & 4)) {
        turned = 0;
    }
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    x = box->x;
    y = box->y;
    z = box->z;
    if (box->parent != 0) {
        x += box->parent->x;
        y += box->parent->y;
        z += box->parent->z;
    }
    sz = 1.0f;
    sy = 1.0f;
    sx = 1.0f;
    if (flags & 8) {
        sx = box->scale[0];
        sy = box->scale[1];
        sz = box->scale[2];
    }
    hits = 0;
    for (i = 0; i < 6; i++) {
        ex = box->size[0] * 0.5f * sx;
        ey = box->size[1] * 0.5f * sy;
        ez = box->size[2] * 0.5f * sz;
        p = D_00238AA8[i];
        nx = *(p++);
        ny = p[0];
        nz = p[1];
        ex *= nx;
        ey *= ny;
        ez *= nz;
        if (turned) {
            px = box->offset[0];
            py = box->offset[1];
            pz = box->offset[2];
            ex += px;
            ey += py;
            ez += pz;
            v[0] = nx;
            v[1] = ny;
            v[2] = nz;
            w[0] = ex;
            w[1] = ey;
            w[2] = ez;
            w[3] = 1.0f;
            c[0] = x;
            c[1] = y;
            c[2] = z;
            c[3] = 1.0f;
            v[3] = 0;
            njUnitMatrix(0);
            MtxTranslateVec(c);
            MtxRotateVec(box->rot);
            MtxTransformFull(v, v);
            MtxTransformFull(w, w);
            px = w[0];
            py = w[1];
            pz = w[2];
            nx = v[0];
            ny = v[1];
            nz = v[2];
        } else {
            px = ex + x;
            py = ey + y;
            pz = ez + z;
        }
        p = at;
        d = ((*(p++)) - px) * nx;
        d += (p[0] - py) * ny;
        d += (p[1] - pz) * nz;
        new_var = d;
        if (new_var < (-40.0f)) {
            continue;
        }
        if (reach < new_var) {
            r = 0.0f;
            break;
        }
        hits++;
        if (hits >= 2) {
            r = 0.0f;
            break;
        }
        r = new_var;
    }
    njPopMatrixEx();
    return r;
}
