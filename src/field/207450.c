#include "common.h"

extern s32 D_00247408;
extern s32 D_0024740C;
extern s32 D_00247410;

s32 FieldScratchInit(s32 arg0) {
    D_00247408 = arg0;
    D_0024740C = arg0;
    D_00247410 = arg0 + 0x30000;
    return arg0 + 0x30000;
}

void FieldScratchReset(void) {
    D_0024740C = D_00247408;
}
