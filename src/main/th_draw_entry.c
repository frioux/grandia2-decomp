/* The renderer: the queue of draw entries and their state. */
#include "common.h"

typedef struct {
    u8 d[0x40];
} __attribute__((packed)) M;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 pad[2];
    Vec pos;
} Item;

typedef struct {
    s32 type;
    u8 unk4[0x68];
} E;

typedef struct N {
    u8 unk0[0x14];
    s16 attr;
    u8 unk16[0x2];
    u32 flags;
    u8 unk1C[0x10];
    struct N *next;
} N;

typedef struct {
    u8 unk0[0xC];
    s32 flags;
} H;

typedef struct {
    s32 unk0;
    s32 unk4;
    N *list;
} T;

/* a queued draw: what to draw and the state it was queued under */
typedef struct {
    s32 flags;
    M m;
    s32 screenPacket;
    s32 constantMaterial;
    s32 blendMode;
    s32 drawType;
    s32 lightPacket;
    Vec pos;
    s32 unk64;
    N *node;
} ThDrawEntry;

extern s32 njFogEnabled;
extern s32 njCnkBlendMode;
extern s32 njConstantMaterialPacked;
extern u32 njControl3DFlags;
extern M *njCurrentMatrix;
extern s32 thCurrentScreenPacket;
extern s32 thCnkDrawType;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern T *thCurrentModelCache;
extern void njCalcPoint(M *, Vec *, Vec *);
extern E thDrawEntries[];
extern s32 thDrawEntryCount;
extern E *thOpaqueEntries[];
extern s32 thOpaqueEntryCount;
extern char D_003FDBB0[];
extern char D_003FDBE0[];
extern void scePrintf(char *, ...);
extern E *thModifierEntries[];
extern s32 thModifierEntryCount;
extern char D_003FDC10[];
extern char D_003FDC40[];
extern s32 thTransEntryCount;
extern E *thTransEntries[];
extern s32 njControl3DToggleBits;
extern char D_003FDC70[];
extern char D_003FDC98[];
extern s16 njConstantAttrAnd, njConstantAttrOr;
extern s32 thCnkForceDoubleSide;

void thDrawEntrySetState(ThDrawEntry *p, s32 n) {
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
        p->blendMode = njCnkBlendMode;
    }
    p->m = *njCurrentMatrix;
    p->screenPacket = thCurrentScreenPacket;
    p->drawType = thCnkDrawType;
    p->constantMaterial = njConstantMaterialPacked;
    if ((thCnkDrawType == 0x16) || (thCnkDrawType == 0x1E)) {
        p->lightPacket = thCurrentEasyLightPacket;
        p->flags &= ~4;
    } else {
        p->lightPacket = thCurrentLightPacket;
        p->flags |= 4;
    }
    if (n != 0) {
        Item *it = *(Item **)thCurrentModelCache;
        p->pos.x = it->pos.x;
        p->pos.y = it->pos.y;
        p->pos.z = it->pos.z;
        njCalcPoint(0, &p->pos, &p->pos);
    }
}

E *__th_drawentry_opaque(void) {
    E *e;

    if (thDrawEntryCount >= 0x640) {
        scePrintf(D_003FDBB0, thDrawEntryCount);
        return thOpaqueEntries[0];
    }
    if (thOpaqueEntryCount >= 0x4B0) {
        scePrintf(D_003FDBE0, thOpaqueEntryCount);
        return thOpaqueEntries[0x4B0 - 1];
    }
    e = &thDrawEntries[thDrawEntryCount++];
    thOpaqueEntries[thOpaqueEntryCount++] = e;
    e->type = 1;
    return e;
}

E *__th_drawentry_modifier(void) {
    E *e;

    if (thDrawEntryCount >= 0x640) {
        scePrintf(D_003FDC10, thDrawEntryCount);
        return thModifierEntries[0];
    }
    if (thModifierEntryCount >= 0x12C) {
        scePrintf(D_003FDC40, thModifierEntryCount);
        return thModifierEntries[0x12C - 1];
    }
    e = &thDrawEntries[thDrawEntryCount++];
    thModifierEntries[thModifierEntryCount++] = e;
    e->type = 1;
    return e;
}

E *__th_drawentry_trans(void) {
    E *e;

    if ((njControl3DToggleBits & 0x300000) == 0x100000) {
        e = __th_drawentry_modifier();
        e->type |= 0x80;
        return e;
    }
    if (thDrawEntryCount >= 0x640) {
        scePrintf(D_003FDC70, thDrawEntryCount);
        return thTransEntries[0];
    }
    if (thTransEntryCount >= 0x3E8) {
        scePrintf(D_003FDC98, thTransEntryCount);
        return thTransEntries[0x3E7];
    }
    e = &thDrawEntries[thDrawEntryCount++];
    thTransEntries[thTransEntryCount++] = e;
    e->type = 1;
    return e;
}

void thCnkStripEntries(void) {
    N *n;

    for (n = thCurrentModelCache->list; n != 0; n = n->next) {
        s32 attr = n->attr;
        ThDrawEntry *p;

        if (njControl3DFlags & 0x800) {
            attr = (s16)(attr & njConstantAttrAnd) | njConstantAttrOr;
        }
        attr >>= 8;
        if (attr & 0x40) {
            n->flags |= 0x200;
        }
        if (attr & 8) {
            n->flags |= 4;
            p = (ThDrawEntry *)__th_drawentry_trans();
        } else {
            n->flags &= ~4;
            p = __th_drawentry_opaque();
        }
        if (attr & 0x10) {
            n->flags |= 8;
        } else {
            n->flags &= ~8;
        }
        if (thCnkDrawType == 0x18) {
            if (thCnkForceDoubleSide != 0) {
                n->flags |= 8;
            } else {
                n->flags &= ~8;
            }
        }
        thDrawEntrySetState(p, ((s32)n->flags >> 2) & 1);
        if ((((H *)thCurrentModelCache)->flags & 0x200) && (n->flags & 4)) {
            p->flags |= 0x100;
        }
        p->node = n;
        p->unk64 = 1;
    }
}
