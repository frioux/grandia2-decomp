#include "common.h"

extern s32 FldMemAlloc(s32);

s32 func_001DB8B0(s32 arg0) {
    return FldMemAlloc(((arg0 * 3) + 5) * 4);
}

s32 MapWallAllocCylinder(void) {
    return FldMemAlloc(0x14);
}
