#include "common.h"

extern char D_003FCE78[];
extern void func_002A6A80(char *);
extern s32 D_002E6C20;
extern s32 D_002E6C24;

void njSetColorClamp(void) {
    func_002A6A80(D_003FCE78);
}

void func_0025CB60(s32 arg0, s32 arg1) {
    D_002E6C20 = arg0;
    D_002E6C24 = arg1;
}
