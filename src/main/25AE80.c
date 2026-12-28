#include "common.h"

extern void func_0025AC50(s32, s32 *);
extern s32 __extendsfdf2();
extern void sprintf();
extern s32 D_003FCA10;
extern s32 D_40D250;

void func_0025AE80(s32 arg0) {
    sprintf(&D_40D250, &D_003FCA10, __extendsfdf2());
    func_0025AC50(arg0, &D_40D250);
}

void func_0025AEE0(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA18);
    sprintf(&D_40D250, name, arg1);
    func_0025AC50(arg0, &D_40D250);
}
