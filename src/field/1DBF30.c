#include "common.h"

extern s32 D_00238ED8;
extern s32 D_00238EDC;
extern s32 D_00238EE4;
extern s32 D_00238EE0;

/* Divides the work memory of the map's grids and returns its end. */
s32 func_001DBF30(s32 work) {
    D_00238ED8 = work;
    work += 0x5C00;
    D_00238EDC = work;
    D_00238EE4 = work;
    work += 0x40000;
    D_00238EE0 = work;
    return work;
}
