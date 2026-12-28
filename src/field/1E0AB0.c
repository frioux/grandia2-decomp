#include "common.h"

typedef struct EvtAreaTable {
    s32 count;
    void *areas;
} EvtAreaTable;

extern EvtAreaTable D_00246EF8;
extern EvtAreaTable *evtAreas;

void func_001E0AB0(void) {
    D_00246EF8.count = 0;
    evtAreas = &D_00246EF8;
}
