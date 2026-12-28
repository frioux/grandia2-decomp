#include "common.h"

typedef struct  {
    u8 d[0x40];
} __attribute__((packed)) M;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    s32 flags;
    M m;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    Vec pos;
} P;
typedef struct  {
    s32 pad[2];
    Vec pos;
} Item;
extern s32 njFogEnabled;
extern s32 D_002E7194;
extern s32 D_002E7154;
extern u32 D_002E6BD8;
extern M *njCurrentMatrix;
extern s32 D_00845C68;
extern s32 D_008459C8;
extern s32 D_00855780;
extern s32 D_008554F8;
extern Item **D_00BB8AFC;
extern void njCalcPoint(M *, Vec *, Vec *);

void func_00267CE0(P *p, s32 n) {
    if (njFogEnabled != 0) {
        p->flags |= 2;
    }
    if (D_002E6BD8 & 0x10) {
        p->flags |= 0x10;
    }
    if (D_002E6BD8 & 0x20) {
        p->flags |= 0x20;
    }
    if (D_002E6BD8 & 0x8000) {
        p->flags |= 0x40;
        p->unk4C = D_002E7194;
    }
    p->m = *njCurrentMatrix;
    p->unk44 = D_00845C68;
    p->unk50 = D_008459C8;
    p->unk48 = D_002E7154;
    if ((D_008459C8 == 0x16) || (D_008459C8 == 0x1E)) {
        p->unk54 = D_00855780;
        p->flags &= ~4;
    } else {
        p->unk54 = D_008554F8;
        p->flags |= 4;
    }
    if (n != 0) {
        Item *it = *D_00BB8AFC;
        p->pos.x = it->pos.x;
        p->pos.y = it->pos.y;
        p->pos.z = it->pos.z;
        njCalcPoint(0, &p->pos, &p->pos);
    }
}
