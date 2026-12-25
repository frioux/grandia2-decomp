#include "common.h"

typedef struct {
    void *unk0;
} Unk165DA0;

typedef struct {
    u8 pad0[8];
    s32 flags;
} Unk12ED98;

extern Unk165DA0 *D_00165DA0;
extern void func_0010F570();

void func_0012ED98(Unk12ED98 *p) {
    Unk165DA0 *obj = D_00165DA0;

    if (obj != NULL) {
        p->flags &= ~2;
        func_0010F570(obj->unk0);
        func_0010F570(obj);
        D_00165DA0 = NULL;
    }
}
