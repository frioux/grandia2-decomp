#include "common.h"

extern s32 gMapPolyGrid;
extern s32 gMapPolyGridPoolBase;
extern s32 gMapPolyGridPoolTop;
extern s32 gMapPolyGridPoolEnd;

/* Divides the work memory of the map's grids and returns its end. */
s32 MapPolyGridMemInit(s32 work) {
    gMapPolyGrid = work;
    work += 0x5C00;
    gMapPolyGridPoolBase = work;
    gMapPolyGridPoolTop = work;
    work += 0x40000;
    gMapPolyGridPoolEnd = work;
    return work;
}
