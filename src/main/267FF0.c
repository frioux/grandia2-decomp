#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E D_00B891F0[];
extern s32 D_00B891EC;
extern s32 D_00BB5758;
extern E *D_00BB47B8[];
extern s32 D_002E7150;
extern char D_003FDC70[];
extern char D_003FDC98[];
extern void scePrintf(char *, ...);
extern E *__th_drawentry_modifier(void);

E *__th_drawentry_trans(void) {
    E *e;

    if ((D_002E7150 & 0x300000) == 0x100000) {
        e = __th_drawentry_modifier();
        e->type |= 0x80;
        return e;
    }
    if (D_00B891EC >= 0x640) {
        scePrintf(D_003FDC70, D_00B891EC);
        return D_00BB47B8[0];
    }
    if (D_00BB5758 >= 0x3E8) {
        scePrintf(D_003FDC98, D_00BB5758);
        return D_00BB47B8[0x3E7];
    }
    e = &D_00B891F0[D_00B891EC++];
    D_00BB47B8[D_00BB5758++] = e;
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
extern T *D_00BB8AFC;
extern u32 D_002E6BD8;
extern s16 njConstantAttrAnd, njConstantAttrOr;
extern s32 D_002E7650;
extern s32 D_008459C8;
extern P *__th_drawentry_opaque(void);
extern void func_00267CE0(P *, s32);

void func_002680D8(void) {
    N *n;

    for (n = D_00BB8AFC->list; n != 0; n = n->next) {
        s32 attr = n->attr;
        P *p;

        if (D_002E6BD8 & 0x800) {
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
        if (D_008459C8 == 0x18) {
            if (D_002E7650 != 0) {
                n->flags |= 8;
            } else {
                n->flags &= ~8;
            }
        }
        func_00267CE0(p, ((s32)n->flags >> 2) & 1);
        if ((((H *)D_00BB8AFC)->flags & 0x200) && (n->flags & 4)) {
            p->flags |= 0x100;
        }
        p->node = n;
        p->unk64 = 1;
    }
}
