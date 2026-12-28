#include "common.h"
#include "field_evtarea.h"

extern EvtAreaTable D_00246EF8;

void EvtAreaInit(void) {
    D_00246EF8.count = 0;
    D_00238EF8 = &D_00246EF8;
}
