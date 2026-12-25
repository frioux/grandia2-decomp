#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u32 flags;
    s32 unk4[3];
    Vec local;
    Vec world;
    s32 unk28[2];
} E;
extern u32 D_002E73D8;
extern f32 D_002E7390, D_002E7394, D_002E7398;
extern f32 D_002E739C, D_002E73A0, D_002E73A4;
extern E D_002E73A8[];
extern void func_00256D60(M *, Vec *, Vec *);
extern void func_00256C70(M *, Vec *, Vec *);

void func_002575F8(void) {
    Vec v;
    Vec w;
    E *e;
    s32 i;

    if (D_002E73D8 & 1) {
        v.x = D_002E7390;
        v.y = D_002E7394;
        v.z = D_002E7398;
        func_00256D60(0, &v, &v);
        D_002E739C = v.x;
        D_002E73A0 = v.y;
        D_002E73A4 = v.z;
    } else {
        D_002E739C = D_002E7390;
        D_002E73A0 = D_002E7394;
        D_002E73A4 = D_002E7398;
    }
    for (i = 2; i < 7; i++) {
        e = &D_002E73A8[i];
        if (e->flags & 1) {
            w.x = e->local.x;
            w.y = e->local.y;
            w.z = e->local.z;
            func_00256C70(0, &w, &w);
            e->world.x = w.x;
            e->world.y = w.y;
            e->world.z = w.z;
        } else {
            e->world.x = e->local.x;
            e->world.y = e->local.y;
            e->world.z = e->local.z;
        }
    }
}
