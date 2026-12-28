#include "common.h"

extern s32 D_0023AED8;
extern s32 D_00249318;
extern s32 D_00249314;

void CamScrStart(s32 arg0) {
    D_0023AED8 = 1;
    D_00249318 = arg0;
}

void CamScrSetTable(s32 arg0) {
    D_00249314 = arg0;
}
