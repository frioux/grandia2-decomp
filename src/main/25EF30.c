#include "common.h"

extern s32 D_002E6AF8;
extern void func_0027A990(s32, s32 *);
extern s32 D_40DAC0;

s32 func_0025EF30(void) {
    return 0;
}

void func_0025EF38(void) {
}

s32 func_0025EF40(void) {
    return 0x3;
}

s32 func_0025EF48(void) {
    return 0;
}

void func_0025EF50(void) {
}

void func_0025EF58(void) {
}

void func_0025EF60(void) {
}

void func_0025EF68(void) {
}

void func_0025EF70(void) {
}

s32 func_0025EF78(s32 *arg0) {
    *arg0 = D_002E6AF8;
    return 0;
}

s32 func_0025EF90(s32 arg0) {
    return (arg0 != 0) ? 0 : -1;
}

s32 func_0025EFA0(s32 arg0) {
    s32 *new_var;
    s32 *temp_new;
    new_var = (temp_new = &D_40DAC0);
    *temp_new = (s32) (arg0 == 1);
    temp_new = (s32 *) (((u8 *) (&D_40DAC0)) + (-0x2540));
    func_0027A990(0x100, new_var);
    D_002E6AF8 = arg0;
    return 0;
}
