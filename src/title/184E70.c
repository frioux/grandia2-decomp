#include "common.h"

extern void func_00184410(s32, s32, s32);
extern s32 func_001849A0();
extern void func_00178E28();
extern s32 func_00179BA8();
extern void func_00179ED8();

void func_00184E70(void) {
    func_00184410(func_001849A0(), 0, 0xA);
}

void func_00184E98(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  do { loop_1: if (func_00179BA8() == 1) { func_00178E28(); } if ((*((s32 (**)(s32, s32, s32, s32)) 0x100030))(arg0, arg1, arg2, arg3) != 0) { if (func_00179BA8() == 1) { func_00178E28(); } func_00179ED8(); goto loop_1; } } while (0);
}

void func_00184F48(s32 arg0, s32 arg1) {
    unsigned int new_var;
    new_var = 1;
    loop_1:
    if ((*((s32 (**)(s32, s32)) 0x100038))(arg0, arg1) == 0) {
        if (func_00179BA8() == new_var) {
            func_00178E28();
        }
        func_00179ED8();
        goto loop_1;
    }
}
