#include "common.h"

extern void func_001F8288();
extern s32 func_001FA328();

void func_001F8C88(s32 arg0, s32 arg1) {
    while (1) {
        if ((*(s32 (**)(s32, s32))0x10037C)(arg0, arg1) == 0) {
            return;
        }
        if (func_001FA328() == 1) {
            func_001F8288();
        }
    }
}
