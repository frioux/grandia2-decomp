#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern void FieldWaitSecond();
extern s32 FieldSoftResetRequested();

void FieldAfsOpenRetry(s32 partition, s32 file) {
    s32 one = 1;

retry:                      /* matching quirk: a loop statement is compiled differently */
    if (afsOpen(partition, file) == 0) {
        if (FieldSoftResetRequested() == one) {
            FieldSoftReset();
        }
        FieldWaitSecond();
        goto retry;
    }
}
