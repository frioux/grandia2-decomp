#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern s32 func_001FA328();

void func_00207C98(s32 arg0, s32 arg1, s32 arg2) {
    if (func_001FA328() == 1) {
        FieldSoftReset();
    }
    (*(s32 (**)(s32, s32, s32))gdFsReqRd32Slot)(arg0, arg1, arg2);
}
