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

void func_002590D8(void *arg0) {
    *((f32 *) (((u8 *) arg0) + 0)) = 0.2f;
    *((f32 *) (((u8 *) arg0) + 4)) = 0.3f;
    *((f32 *) (((u8 *) arg0) + 8)) = 0.5f;
}
