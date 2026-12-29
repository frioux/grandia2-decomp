#include "common.h"

extern void njPrintAdd(s32, s32 *);
extern s32 __extendsfdf2();
extern void sprintf();
extern s32 D_003FCA10;
extern s32 njPrintWork;

void njPrintF(s32 arg0) {
    sprintf(&njPrintWork, &D_003FCA10, __extendsfdf2());
    njPrintAdd(arg0, &njPrintWork);
}

void njPrintH(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA18);
    sprintf(&njPrintWork, name, arg1);
    njPrintAdd(arg0, &njPrintWork);
}
