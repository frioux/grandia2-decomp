#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern s32 FieldSoftResetRequested();

void FieldGdFsReqRead(s32 arg0, s32 arg1, s32 arg2) {
    if (FieldSoftResetRequested() == 1) {
        FieldSoftReset();
    }
    (*(s32 (**)(s32, s32, s32))gdFsReqRd32Slot)(arg0, arg1, arg2);
}
