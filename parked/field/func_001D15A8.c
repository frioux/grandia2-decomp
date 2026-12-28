/* Score 280: right length; registers, operands or order differ. */
#include "common.h"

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
extern void func_00214658(f32 *v);
extern void func_00214698(u8 *rot);
extern void func_002148A8(f32 *v, f32 *out);

f32 func_001D15A8(f32 *at, Box1D15A8 *box, f32 reach) {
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
    f32 pz;
    f32 ex;
    f32 ey;
    f32 ez;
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
    (*((void (**)(void)) 0x10087C))();
    x = box->x;
    y = box->y;
    z = box->z;
    if (box->parent != 0) {
        x += box->parent->x;
        y += box->parent->y;
        z += box->parent->z;
    }
    sx = sy = sz = 1.0f;
    if (flags & 8) {
        sx = box->scale[0];
        sy = box->scale[1];
        sz = box->scale[2];
    }
    hits = 0;
    for (i = 0; i < 6; i++) {
        ex = (box->size[0] * 0.5f) * sx;
        ey = (box->size[1] * 0.5f) * sy;
        ez = (box->size[2] * 0.5f) * sz;
        p = D_00238AA8[i];
        nx = *(p++);
        ny = p[0];
        nz = p[1];
        ex *= nx;
        ey *= ny;
        ez *= nz;
        if (turned) {
            ex += box->offset[0];
            ey += box->offset[1];
            ez += box->offset[2];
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
            (*((void (**)(s32)) 0x100A98))(0);
            func_00214658(c);
            func_00214698(box->rot);
            func_002148A8(v, v);
            func_002148A8(w, w);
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
    (*((void (**)(void)) 0x10080C))();
    return r;
}
