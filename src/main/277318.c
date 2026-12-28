#include "common.h"

extern s32 movVideoDec;

void func_00277318(s32 *arg0, s32 *arg1) {
    *arg0 = *(s32 *)((u8 *)(&movVideoDec) + 0);
    *arg1 = *(s32 *)((u8 *)(&movVideoDec) + 4);
}
