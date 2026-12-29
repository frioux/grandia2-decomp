#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern s32 func_001FA328();

void func_001F8C88(s32 arg0, s32 arg1) {
    int new_var;
    new_var = 1;
    loop_1:
    if (0 != (*((s32 (**)(s32, s32)) gdFsLoadDirSlot))(arg0, arg1)) {
        if (func_001FA328() == new_var) {
            FieldSoftReset();
        }
        goto loop_1;
    }
}
