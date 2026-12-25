#include "common.h"

extern char D_003FBDC0[];
extern void func_002A6A80(char *);
extern char D_003FBDD0[];

void njAlphaMode(void) {
    func_002A6A80(D_003FBDC0);
}

void njBezierSpline(void) {
    func_002A6A80(D_003FBDD0);
}
