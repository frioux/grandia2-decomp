#include "common.h"

typedef struct EvtAreaTable {
    s32 count;
    void *areas;
} EvtAreaTable;

extern EvtAreaTable D_00246EF8;
extern EvtAreaTable *D_00238EF8;

void func_001E0AB0(void) {
    D_00246EF8.count = 0;
    D_00238EF8 = &D_00246EF8;
}
