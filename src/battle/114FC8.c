#include "common.h"
#include "battle.h"

extern void func_00109770(void);

void func_00114FC8(s32 arg0, s32 arg1) {
    if (arg1 == -0x17 || arg1 == -0x21) {
        func_00109770();
    }
}
