#include "common.h"

extern s32 D_002E715C;
extern char D_003FC9D0[];
extern void func_002A6A80(char *);

void func_0025ABD0(s32 value) {
    D_002E715C = value;
}

void njPolygonCullingSize(void) {
    func_002A6A80(D_003FC9D0);
}
