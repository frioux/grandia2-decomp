#include "common.h"

extern char D_003FC480[];
extern void func_002A6A80(char *);
extern char D_003FC498[];

void njGenerateFogTable(void) {
    func_002A6A80(D_003FC480);
}

void njGenerateFogTable2(void) {
    func_002A6A80(D_003FC498);
}
