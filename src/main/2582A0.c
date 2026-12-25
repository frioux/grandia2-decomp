#include "common.h"

extern char D_003FC368[];
extern void func_002A6A80(char *);
extern char D_003FC378[];

void njDrawPoint2D(void) {
    func_002A6A80(D_003FC368);
}

void njDrawPoint3D(void) {
    func_002A6A80(D_003FC378);
}
