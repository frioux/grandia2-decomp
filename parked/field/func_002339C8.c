/* score 262 - 2 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

extern void *FieldHeapAlloc(s32);
extern void *D_00239890;

void func_002339C8(s32 arg0) {
    D_00239890 = FieldHeapAlloc(0x8800);
    (*(void (**)(void *, s32))0x100720)(D_00239890, 0x200);
    (*(void (**)(s32, s32))0x100724)(arg0, 0x1000);
}
