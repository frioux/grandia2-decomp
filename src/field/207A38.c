#include "common.h"

extern void func_001F8288();
extern void func_001F8490();
extern s32 func_001FA328();

void func_00207A38(s32 arg0, s32 arg1) {
    int new_var;
    new_var = 1;
    loop_1:
    if ((*((s32 (**)(s32, s32)) 0x100038))(arg0, arg1) == 0) {
        if (func_001FA328() == new_var) {
            func_001F8288();
        }
        func_001F8490();
        goto loop_1;
    }
}
