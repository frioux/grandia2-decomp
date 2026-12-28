#include "common.h"

s32 func_001E4AE0(void);
s32 func_001E49E8(void);
void func_001E4BD8(void);

typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;

typedef struct MapPathNode {
    f32 x;
    f32 y;
    f32 z;
    u8 type;
    u8 padD;
    s16 event;
} MapPathNode;
extern MapPathWork *D_002390EC;
extern MapPathNode *D_00239540;
extern s32 D_00246F10;
extern s32 D_00246F14;

typedef struct {
    s16 unk0;
    s16 start;
    s16 count;
} Req;
s32 func_001E4898(Req *arg0) {
    s32 i;
    s32 r, r2, ret;
    MapPathNode *p;

    i = 0;
    D_00246F10 = arg0->count;
    if (arg0->count > 0) {
        do {
            p = &D_00239540[arg0->start + i];
            D_002390EC->x[i] = p->x;
            D_002390EC->y[i] = p->y;
            D_002390EC->z[i] = p->z;
            D_002390EC->e[i] = p->event;
            D_002390EC->c[i] = p->type;
            i++;
        } while (i < D_00246F10);
    }
    func_001E4BD8();
    D_00246F10 = 0;
    if ((u32)(D_00246F14 - 1) >= 0x220) return -1;
    if (D_00246F14 < 0x41) {
        r = func_001E49E8();
        if (r < 0) {
            r = func_001E4AE0();
            if (r < 0) return -1;
            r |= 0x10000;
        }
    } else {
        r = func_001E4AE0();
        if (r < 0) return -1;
        r |= 0x10000;
    }
    return r;
}
