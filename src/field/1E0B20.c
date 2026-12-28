#include "common.h"

extern s32 D_00238EFC;
extern s32 *D_00238EF8;

s32 EvtAreaGetUse(void) {
    return D_00238EFC;
}

void EvtAreaSetUse(s32 value) {
    D_00238EFC = value;
}

void EvtAreaClearCount(void) {
    *D_00238EF8 = 0;
}

void EvtAreaSetCount(s32 arg0) {
    *D_00238EF8 = arg0;
}

s32 EvtAreaGetCount(void) {
    return *D_00238EF8;
}
