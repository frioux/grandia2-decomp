#include "common.h"

extern void func_001A08A8(s32, s32, s32);
extern s32 D_00236E78;
extern s32 D_00236E7C;

void func_0019EAD8(void) {
    func_001A08A8(D_00236E78, 0, 0x20000);
    func_001A08A8(D_00236E7C, 0, 0x2000);
}
