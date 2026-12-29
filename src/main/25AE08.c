#include "common.h"

extern void njPrintAdd();
extern void sprintf(char *, char *, ...);
extern char njPrintWork[];

void njPrintC(void) {
    njPrintAdd();
}

void njPrintColor(void) {
}

void njPrintD(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA08);
    sprintf(njPrintWork, name, arg1);
    njPrintAdd(arg0, njPrintWork);
}
