#include "common.h"

extern char D_003FC388[];
extern void func_002A6A80(char *);
extern char D_003FC3A0[];
extern s32 D_002E74F8;

void njDrawPolygon3D(void) {
    func_002A6A80(D_003FC388);
}

void njDrawPolygon3DEx(void) {
    func_002A6A80(D_003FC3A0);
}

void func_00258338(void) {
    D_002E74F8 &= 0xFFFFFFEF;
}
