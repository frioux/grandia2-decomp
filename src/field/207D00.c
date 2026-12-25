#include "common.h"

extern short func_001F8288();
extern void func_001F8490();
extern s32 func_001FA328();

void func_00207D00(void) {
    (*(void (**)(void))0x100384)();
}

s32 func_00207D28(s32 arg0) {
    int new_var;
    new_var = 1;
    loop_1:
    if ((*((s32 (**)(s32)) 0x100300))(arg0) != 0) {
        if (func_001FA328() == new_var) {
            func_001F8288();
        }
        func_001F8490();
        goto loop_1;
    }
    return 0;
}
