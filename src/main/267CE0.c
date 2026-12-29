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
extern s32 njCnkBlendMode;
extern s32 njConstantMaterialPacked;
extern u32 njControl3DFlags;
extern M *njCurrentMatrix;
extern s32 thCurrentScreenPacket;
extern s32 thCnkDrawType;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern Item **thCurrentModelCache;
extern void njCalcPoint(M *, Vec *, Vec *);

void thDrawEntrySetState(P *p, s32 n) {
    if (njFogEnabled != 0) {
        p->flags |= 2;
    }
    if (njControl3DFlags & 0x10) {
        p->flags |= 0x10;
    }
    if (njControl3DFlags & 0x20) {
        p->flags |= 0x20;
    }
    if (njControl3DFlags & 0x8000) {
        p->flags |= 0x40;
        p->unk4C = njCnkBlendMode;
    }
    p->m = *njCurrentMatrix;
    p->unk44 = thCurrentScreenPacket;
    p->unk50 = thCnkDrawType;
    p->unk48 = njConstantMaterialPacked;
    if ((thCnkDrawType == 0x16) || (thCnkDrawType == 0x1E)) {
        p->unk54 = thCurrentEasyLightPacket;
        p->flags &= ~4;
    } else {
        p->unk54 = thCurrentLightPacket;
        p->flags |= 4;
    }
    if (n != 0) {
        Item *it = *thCurrentModelCache;
        p->pos.x = it->pos.x;
        p->pos.y = it->pos.y;
        p->pos.z = it->pos.z;
        njCalcPoint(0, &p->pos, &p->pos);
    }
}
