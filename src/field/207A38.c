#include "common.h"

extern void func_001F8288();
extern void func_001F8490();
extern s32 func_001FA328();

void func_00207A38(s32 partition, s32 file) {
    s32 one = 1;

retry:                      /* matching quirk: a loop statement is compiled differently */
    if ((*(s32 (**)(s32, s32)) 0x100038)(partition, file) == 0) {
        if (func_001FA328() == one) {
            func_001F8288();
        }
        func_001F8490();
        goto retry;
    }
}
