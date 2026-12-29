#include "common.h"
#include "field_evtarea.h"

extern EvtAreaTable gEvtAreaTable;

void EvtAreaInit(void) {
    gEvtAreaTable.count = 0;
    evtAreas = &gEvtAreaTable;
}
