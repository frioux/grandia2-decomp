#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern s32 func_001FA328();

void func_001F8C88(s32 arg0, s32 arg1) {
    while (1) {
        if ((*(s32 (**)(s32, s32))gdFsLoadDirSlot)(arg0, arg1) == 0) {
            return;
        }
        if (func_001FA328() == 1) {
            FieldSoftReset();
        }
    }
}
