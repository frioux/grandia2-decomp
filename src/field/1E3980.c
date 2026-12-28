#include "common.h"

extern u8 *mapPathWork;
extern u8 *mapSplineSecondDeriv[];
extern u8 *D_00246F24;
extern u8 *D_00246F28;
extern u8 *mapSplineStepLengths;
extern s32 *D_00238F68;

u8 *func_001E3980(u8 *base) {
    u8 *p = base + 0xFF30;

    mapSplineSecondDeriv[0] = p;
    p += 0x54;
    mapSplineSecondDeriv[1] = p;
    p += 0x54;
    mapSplineSecondDeriv[2] = p;
    p += 0x54;
    D_00246F24 = p;
    p += 0x54;
    D_00246F28 = p;
    p += 0x54;
    mapPathWork = base;
    mapSplineStepLengths = p;
    *D_00238F68 = 0;
    return base + 0x1AAD4;
}
