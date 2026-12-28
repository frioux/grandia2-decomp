#include "common.h"

extern s32 D_00238EFC;
extern s32 *evtAreas;

s32 func_001E0B20(void) {
    return D_00238EFC;
}

void func_001E0B30(s32 value) {
    D_00238EFC = value;
}

void func_001E0B40(void) {
    *evtAreas = 0;
}

void EvtAreaSetCount(s32 arg0) {
    *evtAreas = arg0;
}

s32 EvtAreaGetCount(void) {
    return *evtAreas;
}
