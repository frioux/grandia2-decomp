#include "common.h"

extern void func_0025AC50();
extern void sprintf(char *, char *, ...);
extern char D_0040D250[];

void func_0025AE08(void) {
    func_0025AC50();
}

void func_0025AE10(void) {
}

void func_0025AE18(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA08);
    sprintf(D_0040D250, name, arg1);
    func_0025AC50(arg0, D_0040D250);
}
