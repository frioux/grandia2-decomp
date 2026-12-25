#include "common.h"

extern void memset(s32 *, s32, s32);
extern s32 D_401B20;
extern s32 D_401E20;

void func_002520A8(void) {
    memset(&D_401E20, 0, 0x83C0);
    memset(&D_401B20, 0, 0x300);
}
