#include "common.h"

extern char D_003FBE38[];
extern void func_002A6A80(char *);
extern char D_003FBE50[];
extern char D_003FBE70[];
extern char D_003FBE80[];
extern char D_003FBE90[];
extern char D_003FBEA0[];
extern void func_00266490(s32);
extern void func_00268540(s32, s32);

void njCardinalSpline(void) {
    func_002A6A80(D_003FBE38);
}

void func_00257068(void) {
}

void njChangeTextureMemorySize(void) {
    func_002A6A80(D_003FBE50);
}

void njClearMatrix(void) {
    func_002A6A80(D_003FBE70);
}

void njClip2D(void) {
    func_002A6A80(D_003FBE80);
}

void njClipZ(void) {
    func_002A6A80(D_003FBE90);
}

void njCloseBinary(void) {
    func_002A6A80(D_003FBEA0);
}

void func_002570C0(s32 arg0) {
    func_00266490(0x1A);
    func_00268540(arg0, 0);
}
