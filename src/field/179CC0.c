#pragma oldas
#include "common.h"
#include "slots.h"
extern s32 D_00236460;
extern s8 D_00239808;
extern s8 D_0023980E;
extern void DebugPerfPrint(void);
extern void func_0021CEA0(double);

void func_00179CC0(void) {
    if (D_00236460 != 0) {
        func_0021CEA0(100.0);
    }
    njPrintSize(D_0023980E);
    if (D_00239808 == 1) {
        DebugPerfPrint();
    }
}
