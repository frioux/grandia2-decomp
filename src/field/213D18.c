#include "common.h"

typedef struct CamScrTable {
    s32 count;
    s32 offs[1];
} CamScrTable;
extern CamScrTable *D_00249314;
void *func_00213D18(s32 arg0) {
    CamScrTable *t = D_00249314;

    CamScrTable *q = (CamScrTable *)((u8 *)t + arg0 - arg0);

    if (t == ((void *)0)) {
        return ((void *)0);
    }
    if (arg0 >= t->count) {
        return ((void *)0);
    }
    if (arg0 < 0) {
        return ((void *)0);
    }
    return (u8 *)t + q->offs[arg0];
}
