#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern s32 FieldSoftResetRequested();

void FieldGdFsLoadDirRetry(s32 arg0, s32 arg1) {
    while (1) {
        if ((*(s32 (**)(s32, s32))gdFsLoadDirSlot)(arg0, arg1) == 0) {
            return;
        }
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
    }
}
