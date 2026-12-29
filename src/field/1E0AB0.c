#include "common.h"
#include "field_evtarea.h"

extern EvtAreaTable D_00246EF8;

void EvtAreaInit(void) {
    D_00246EF8.count = 0;
    evtAreas = &D_00246EF8;
}
