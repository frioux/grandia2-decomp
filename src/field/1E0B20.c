#include "common.h"

extern s32 evtAreaUse;
extern s32 *evtAreas;

s32 EvtAreaGetUse(void) {
    return evtAreaUse;
}

void EvtAreaSetUse(s32 value) {
    evtAreaUse = value;
}

void EvtAreaClearCount(void) {
    *evtAreas = 0;
}

void EvtAreaSetCount(s32 arg0) {
    *evtAreas = arg0;
}

s32 EvtAreaGetCount(void) {
    return *evtAreas;
}
