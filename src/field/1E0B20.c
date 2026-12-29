#include "common.h"
#include "field_evtarea.h"

s32 EvtAreaGetUse(void) {
    return evtAreaUse;
}

void EvtAreaSetUse(s32 use) {
    evtAreaUse = use;
}

void EvtAreaClearCount(void) {
    evtAreas->count = 0;
}

void EvtAreaSetCount(s32 count) {
    evtAreas->count = count;
}

s32 EvtAreaGetCount(void) {
    return evtAreas->count;
}
