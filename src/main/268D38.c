#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    s32 flags;
    s32 unk4;
    Vec pos;
    s32 ang[3];
    Vec scl;
} O;
typedef struct  {
    f32 m[4][4];
} M;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V4;
extern s32 D_002E719C;
extern s32 func_00268EE8(s32, void *, s32);
extern void func_0025D690(M *, f32, f32, f32);
extern void func_00268A78(M *, void *);
extern void func_0025A3E0(M *, M *);
extern void func_00268BE0(M *, s32, s32, s32);
extern void func_0025BEA0(M *, s32);
extern void func_0025C228(M *, s32);
extern void func_0025C320(M *, s32);
extern void func_0025C450(M *, f32, f32, f32);

s32 func_00268D38(M *m, O *o, s32 frame) {
    V4 v;
    V4 w;
    M rot;
    s32 flags = o->flags;

    if ((D_002E719C == 0) || (flags & 0x40)) {
        return 0;
    }
    {
        if (func_00268EE8(1, &v, frame) != 0) {
            func_0025D690(m, v.x, v.y, v.z);
        } else {
            func_0025D690(m, o->pos.x, o->pos.y, o->pos.z);
        }
        if (func_00268EE8(0x2000, &v, frame) != 0) {
            func_00268A78(&rot, &v);
            func_0025A3E0(m, &rot);
        } else if (func_00268EE8(2, &w, frame) != 0) {
            func_00268BE0(m, *((s32 *) (&w.x)), *((s32 *) (&w.y)), *((s32 *) (&w.z)));
        } else {
            func_0025BEA0(m, o->ang[0]);
            func_0025C228(m, o->ang[1]);
            func_0025C320(m, o->ang[2]);
        }
        if (func_00268EE8(4, &v, frame) != 0) {
            if (v.x < (-10000.0f)) {
                v.x = o->scl.x;
                v.y = o->scl.y;
                v.z = o->scl.z;
            }
            func_0025C450(m, v.x, v.y, v.z);
        } else {
            func_0025C450(m, o->scl.x, o->scl.y, o->scl.z);
        }
        return 1;
    }
}
