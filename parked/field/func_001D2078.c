/* Score 1335: the collision loops; register use differs. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Parent1D2078;

typedef struct {
    u8 pad0[7];
    s8 flags;
    u8 pad8[4];
    Parent1D2078 *parent;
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
} Box1D2078;

typedef struct {
    u8 pad0[5];
    s8 kind;
} Thing1D2078;
typedef f32 Vec1D2078[4];
extern Vec1D2078 *D_0023A3D4;
extern Vec1D2078 D_00238C10[8];
extern void func_00214660(f32 x, f32 y, f32 z);
extern void func_00214698(u8 *rot);
extern void func_002146B8(u8 *angle);
extern void func_002148A8(f32 *v, f32 *out);
extern Thing1D2078 *D_00246D84;
extern s32 func_001E0B60(void);
extern Thing1D2078 *func_001E1B18(s32 index);
extern s32 func_001E1200(f32 *point, Thing1D2078 *thing, f32 radius);

s32 func_001D2078(f32 *at, Box1D2078 *box) {
    f32 v[4];
    Vec1D2078 *points = D_0023A3D4;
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
    s32 inside;
    Thing1D2078 *t;
    (*(void (**)(void))0x10087C)();
    (*(s32 (**)(s32))0x100A98)(0);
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
    do {
    }
    while (0);
    p = at;
    func_00214660(x + (*(p++)), y + p[0], z + p[1]);
    if (turned) {
        func_00214698(box->rot);
    }
    func_002146B8(box->angle);
    sx = box->size[0] * 0.5f;
    sz = box->size[2] * 0.5f;
    sy = box->size[1] * 0.5f;
    for (i = 0; i < 8; i++) {
        v[3] = 1.0f;
        p = D_00238C10[i];
        v[0] = *(p++);
        v[1] = p[0];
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
        func_002148A8(v, points[i]);
    }
    n = func_001E0B60();
    inside = 0;
    out = points[0];
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            t = func_001E1B18(j);
            if ((t->kind == 5) && (t != D_00246D84)) {
                if (func_001E1200(out, t, 0.0f) != 0) {
                    inside++;
                    break;
                }
            }
        }
        out += 4;
    }
    (*(void (**)(void))0x10080C)();
    do {
    }
    while (0);
    return inside == 8;
}
