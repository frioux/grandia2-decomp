#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E thDrawEntries[];
extern s32 thDrawEntryCount;
extern s32 thTransEntryCount;
extern E *thTransEntries[];
extern s32 njControl3DToggleBits;
extern char D_003FDC70[];
extern char D_003FDC98[];
extern void scePrintf(char *, ...);
extern E *__th_drawentry_modifier(void);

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

typedef struct N {
    u8 pad0[0x14];
    s16 attr;
    u8 pad16[2];
    u32 flags;
    u8 pad1C[0x10];
    struct N *next;
} N;
typedef struct {
    u8 pad0[0xC];
    s32 flags;
} H;
typedef struct {
    s32 unk0;
    s32 unk4;
    N *list;
} T;
typedef struct {
    s32 flags;
    u8 pad[0x60];
    s32 unk64;
    N *node;
} P;
extern T *thCurrentModelCache;
extern u32 njControl3DFlags;
extern s16 njConstantAttrAnd, njConstantAttrOr;
extern s32 D_002E7650;
extern s32 thCnkDrawType;
extern P *__th_drawentry_opaque(void);
extern void thDrawEntrySetState(P *, s32);

void thCnkStripEntries(void) {
    N *n;

    for (n = thCurrentModelCache->list; n != 0; n = n->next) {
        s32 attr = n->attr;
        P *p;

        if (njControl3DFlags & 0x800) {
            attr = (s16)(attr & njConstantAttrAnd) | njConstantAttrOr;
        }
        attr >>= 8;
        if (attr & 0x40) {
            n->flags |= 0x200;
        }
        if (attr & 8) {
            n->flags |= 4;
            p = (P *)__th_drawentry_trans();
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
            if (D_002E7650 != 0) {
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
