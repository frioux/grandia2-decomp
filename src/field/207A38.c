#include "common.h"
#include "slots.h"

extern void FieldSoftReset();
extern void FieldWaitSecond();
extern s32 func_001FA328();

void FieldAfsOpenRetry(s32 partition, s32 file) {
    s32 one = 1;

retry:                      /* matching quirk: a loop statement is compiled differently */
    if (afsOpen(partition, file) == 0) {
        if (func_001FA328() == one) {
            FieldSoftReset();
        }
        FieldWaitSecond();
        goto retry;
    }
}
