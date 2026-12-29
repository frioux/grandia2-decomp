#include "common.h"

extern void FieldFatalError();
extern u32 gFieldScratchTop;
extern u32 gFieldScratchLimit;

u32 FldMemAlloc(u32 arg0) {
    u32 temp_a0;
    u32 temp_a1;
    s32 temp_new;
    temp_a1 = gFieldScratchTop;
    temp_new = ((arg0 >> 2) * 4) + 0x10;
    temp_a0 = temp_a1 + temp_new;
    if (temp_a0 >= ((u32) gFieldScratchLimit)) {
        FieldFatalError(0, temp_a1);
        return 0U;
    }
    gFieldScratchTop = temp_a0;
    return temp_a1;
}
