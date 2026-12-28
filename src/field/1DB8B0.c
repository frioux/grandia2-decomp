#include "common.h"

extern s32 FieldScratchAlloc(s32);

s32 func_001DB8B0(s32 arg0) {
    return FieldScratchAlloc(((arg0 * 3) + 5) * 4);
}

s32 func_001DB8D8(void) {
    return FieldScratchAlloc(0x14);
}
