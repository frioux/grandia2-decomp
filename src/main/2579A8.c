#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 flags;
    s32 unk4[3];
    Vec local;
    Vec world;
    s32 unk28[2];
} E;
extern s32 D_002E7260;
extern f32 D_002E7214, D_002E7218, D_002E721C;
extern f32 D_002E7220, D_002E7224, D_002E7228;
extern E D_002E7230[];
extern void func_00256D60(M *, Vec *, Vec *);
extern void func_00256C70(M *, Vec *, Vec *);

void func_002579A8(void) {
    Vec v;
    Vec w;
    E *e;
    s32 i;

    if (D_002E7260 != 0) {
        v.x = D_002E7214;
        v.y = D_002E7218;
        v.z = D_002E721C;
        func_00256D60(0, &v, &v);
        D_002E7220 = v.x;
        D_002E7224 = v.y;
        D_002E7228 = v.z;
    } else {
        D_002E7220 = D_002E7214;
        D_002E7224 = D_002E7218;
        D_002E7228 = D_002E721C;
    }
    for (i = 2; i < 7; i++) {
        e = &D_002E7230[i];
        if (e->flags != 0) {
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
