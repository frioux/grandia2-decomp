#include "common.h"

extern s16 D_0023B1F8;
extern s16 D_0023B1FA;

void func_00224BC8(s16 value) {
    D_0023B1F8 = value;
}

void func_00224BD8(s32 arg0) {
    D_0023B1FA = arg0 & 1;
}
