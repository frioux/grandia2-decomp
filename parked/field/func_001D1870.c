/* Score 685: right length; registers, operands or order differ. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Parent1D15A8;

typedef struct {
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
extern f32 D_00246D74;
extern f32 D_00246D78;
extern f32 D_00246D7C;
extern f32 D_00246D80;

s32 func_001D1870(f32 *at, Box1D15A8 *box, f32 reach) {
    f32 v[4];
    f32 w[4];
    f32 c[4];
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 py;
    f32 px;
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
    s32 r = 1;
    turned = 1;
    if (!(flags & 4)) {
        turned = 0;
    }
    (*(s32 (**)())njPushMatrixExSlot)(at);
    x = box->x;
    y = box->y;
    z = box->z;
    if (box->parent != 0) {
        x += box->parent->x;
        y += box->parent->y;
        z += box->parent->z;
    }
    sx = (sy = (sz = 1.0f));
    if (flags & 8) {
        sx = box->scale[0];
        sy = box->scale[1];
        sz = box->scale[2];
    }
    hits = 0;
    for (i = 0; i < 6; i++) {
        px = (box->size[0] * 0.5f) * sx;
        py = (box->size[1] * 0.5f) * sy;
        pz = (box->size[2] * 0.5f) * sz;
        p = D_00238AA8[i];
        nx = *(p++);
        ny = p[0];
        nz = p[1];
        px *= nx;
        py *= ny;
        pz *= nz;
        if (turned) {
            px += box->offset[0];
            py += box->offset[1];
            pz += box->offset[2];
            v[0] = nx;
            v[1] = ny;
            v[2] = nz;
            w[0] = px;
            w[1] = py;
            w[2] = pz;
            w[3] = 1.0f;
            c[0] = x;
            c[1] = y;
            c[2] = z;
            c[3] = 1.0f;
            v[3] = 0;
            (*(void (**)())njUnitMatrixSlot)(0, flags);
            MtxTranslateVec(c);
            MtxRotateVec(box->rot);
            MtxTransformFull(v, v);
            MtxTransformFull(w, w);
            px = w[0];
            do {
                py = w[1];
            }
            while (0);
            pz = w[2];
            nx = v[0];
            ny = v[1];
            nz = v[2];
        } else {
            px += x;
            py += y;
            pz += z;
        }
        p = at;
        d = ((*(p++)) - px) * nx;
        d += (p[0] - py) * ny;
        d += (p[1] - pz) * nz;
        if (d < 0.0f) {
            continue;
        }
        if (reach < d) {
            r = 0;
            break;
        }
        hits++;
        if (hits >= 2) {
            r = 0;
            break;
        }
        D_00246D74 = -nx;
        D_00246D78 = ny;
        D_00246D7C = -nz;
        D_00246D80 = box->size[i >> 1];
    }
    njPopMatrixEx();
    return r;
}
