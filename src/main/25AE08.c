#include "common.h"

extern void func_0025AC50();
extern void sprintf(char *, char *, ...);
extern char D_0040D250[];

void njPrintC(void) {
    func_0025AC50();
}

void njPrintColor(void) {
}

void njPrintD(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA08);
    sprintf(D_0040D250, name, arg1);
    func_0025AC50(arg0, D_0040D250);
}
