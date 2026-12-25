#include "common.h"

extern s32 D_00820B90;
extern s32 D_00820B94;
extern u32 *D_00820BA8;

void func_002605A0(void) {
    D_00820B90 = (s32)D_00820BA8;
    D_00820B94 = 0;
    D_00820BA8++;
}
