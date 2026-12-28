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

extern s32 D_0023AED8;
extern u8 D_00239DB8[];
extern s32 D_00249318;
extern void func_00207578(s32, s32, s32);
extern s32 func_002075C0(s32, s32, s32);
extern void *func_00213D18(s32);
extern s32 func_00210500(s32, u8 *, void *);

void func_00213D58(void) {
    switch (D_0023AED8) {
    case 0:
        func_00207578(0x18, 0, 0);
        func_00207578(0x18, 1, 0);
        return;
    case 2:
        func_00207578(0x18, 1, 0);
        D_0023AED8 = func_00210500(D_0023AED8, D_00239DB8, 0);
        break;
    case 1:
        func_00207578(0x18, 0, 1);
        func_00207578(0x18, 1, 0);
        {
            void *script = func_00213D18(D_00249318);

            D_0023AED8 = func_00210500(D_0023AED8, D_00239DB8, script);
        }
        break;
    case 3:
        if (func_002075C0(0x18, 1, 0) != 0) {
            D_0023AED8 = 2;
            D_0023AED8 = func_00210500(2, D_00239DB8, 0);
        }
        break;
    case 4:
        D_0023AED8 = 0;
        return;
    }
    switch (D_0023AED8) {
    case 0:
        func_00207578(0x18, 0, 0);
        return;
    case 2:
        func_00207578(0x18, 1, 0);
        return;
    case 3:
        func_00207578(0x18, 1, 1);
        return;
    case 4:
        D_0023AED8 = 0;
        break;
    }
}
