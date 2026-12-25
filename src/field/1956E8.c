#include "common.h"

extern s32 func_00192360(s32);
extern void func_0019EAD8(s32);

void func_001956E8(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 & 0xFF;
    if (temp_s0 == 0xFF) {
        func_0019EAD8(0);
        return;
    }
    if (func_00192360(0x8DF) != 0) {
        func_0019EAD8(0);
        return;
    }
    func_0019EAD8(temp_s0);
}
