#include "common.h"

extern s32 D_00238EFC;
extern s32 *D_00238EF8;

s32 func_001E0B20(void) {
    return D_00238EFC;
}

void func_001E0B30(s32 value) {
    D_00238EFC = value;
}

void func_001E0B40(void) {
    *D_00238EF8 = 0;
}

void EvtAreaSetCount(s32 arg0) {
    *D_00238EF8 = arg0;
}

s32 func_001E0B60(void) {
    return *D_00238EF8;
}
