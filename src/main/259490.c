#include "common.h"

extern char D_003FC5E0[];
extern void func_002A6A80(char *);
extern char D_003FC5F8[];
extern s32 D_002E8470;
extern s32 D_002E6C0C;
extern s32 D_002E6C10;

void njGetTranslation(void) {
    func_002A6A80(D_003FC5E0);
}

void njHermiteSpline(void) {
    func_002A6A80(D_003FC5F8);
}

void func_002594B0(s32 value) {
    D_002E8470 = value;
}

void func_002594C0(s32 arg0, s32 arg1) {
    D_002E6C0C = arg0;
    D_002E6C10 = arg1;
}
