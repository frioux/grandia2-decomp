#include "common.h"

extern s32 D_002E6AF0;
extern s32 *D_0040A71C;
extern s32 *D_0040A718;
extern s32 D_0040A724;
extern s32 D_0040A6D0;

void func_00256A20(void) {
    D_0040A718 = &D_0040A6D0;
    D_0040A71C = (s32 *)&D_0040A718;
    D_0040A724 = 0;
    D_002E6AF0 = 0;
}
