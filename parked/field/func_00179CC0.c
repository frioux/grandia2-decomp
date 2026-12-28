/* PARKED at score 130: register allocation and instruction order differ. */
#include "common.h"
/* parked, score 165: the disc leaves a nop in the delay slot of the first call */

extern s32 D_00236460;
extern s8 D_00239808;
extern s8 D_0023980E;
extern void func_0017E898(void);
extern void func_0021CEA0(double);

void func_00179CC0(void) {
    if (D_00236460 != 0) {
        func_0021CEA0(100.0);
    }
    do {
    } while (0);
    (*(void (**)(u16))0x100830)(D_0023980E);
    if (D_00239808 == 1) {
        func_0017E898();
    }
}
