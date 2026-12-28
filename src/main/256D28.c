#include "common.h"

extern char D_003FBDE0[];
extern void scePrintf(char *);
extern char D_003FBDF0[];

void njCalcPoints(void) {
    scePrintf(D_003FBDE0);
}

void njCalcScreen(void) {
    scePrintf(D_003FBDF0);
}

s32 func_00256D48(void) {
    return 0x500000;
}
