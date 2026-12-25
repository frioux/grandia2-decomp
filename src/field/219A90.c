#include "common.h"

extern void func_00219AF8(s32);
extern void func_00219D98(s32);
extern void func_0021A170(s32);

void func_00219A90(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg0 & 6;
    if (temp_s0 == 0) {
        func_00219AF8(arg1);
    }
    if (temp_s0 == 2) {
        func_00219D98(arg1);
    }
    if (temp_s0 == 4) {
        func_0021A170(arg1);
    }
}
