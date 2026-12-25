#include "common.h"

extern char D_003FBDE0[];
extern void func_002A6A80(char *);
extern char D_003FBDF0[];

void njCalcPoints(void) {
    func_002A6A80(D_003FBDE0);
}

void njCalcScreen(void) {
    func_002A6A80(D_003FBDF0);
}

s32 func_00256D48(void) {
    return 0x500000;
}
