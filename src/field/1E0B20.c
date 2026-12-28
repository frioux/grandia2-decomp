#include "common.h"
#include "field_evtarea.h"

s32 EvtAreaGetUse(void) {
    return D_00238EFC;
}

void EvtAreaSetUse(s32 use) {
    D_00238EFC = use;
}

void EvtAreaClearCount(void) {
    D_00238EF8->count = 0;
}

void EvtAreaSetCount(s32 count) {
    D_00238EF8->count = count;
}

s32 EvtAreaGetCount(void) {
    return D_00238EF8->count;
}
