#include "common.h"

extern char D_003FC388[];
extern void func_002A6A80(char *);
extern char D_003FC3A0[];

void njDrawPolygon3D(void) {
    func_002A6A80(D_003FC388);
}

void njDrawPolygon3DEx(void) {
    func_002A6A80(D_003FC3A0);
}
