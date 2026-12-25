/* score 1675, 40 rows differ: 396 bytes against the disc's 424. */
#include "common.h"

typedef struct N {
    u8 pad0[0x14];
    s16 attr;
    u8 pad16[2];
    s32 flags;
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
extern u16 D_002E6C20, D_002E6C24;
extern s32 D_002E7650;
extern s32 D_008459C8;
extern P *func_00267FF0(void);
extern P *func_00267E90(void);
extern void func_00267CE0(P *, s32);

void func_002680D8(void) {
    N *n;

    for (n = D_00BB8AFC->list; n != 0; n = n->next) {
        s16 attr = n->attr;
        P *p;

        if (D_002E6BD8 & 0x800) {
            attr = (attr & D_002E6C20) | D_002E6C24;
        }
        attr >>= 8;
        if (attr & 0x40) {
            n->flags |= 0x200;
        }
        if (attr & 8) {
            n->flags |= 4;
            p = func_00267FF0();
        } else {
            n->flags &= ~4;
            p = func_00267E90();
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
        func_00267CE0(p, (n->flags >> 2) & 1);
        if ((((H *)D_00BB8AFC)->flags & 0x200) && (n->flags & 4)) {
            p->flags |= 0x100;
        }
        p->node = n;
        p->unk64 = 1;
    }
}

