#include "common.h"
#include "slots.h"

extern void TitleSoftReset();
extern s32 TitleSoftResetRequested();
extern void TitleRetryWait();

void TitleAfsLoadPartitionRetry(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  do { loop_1: if (TitleSoftResetRequested() == 1) { TitleSoftReset(); } if (afsLoadPartition(arg0, arg1, arg2, arg3) != 0) { if (TitleSoftResetRequested() == 1) { TitleSoftReset(); } TitleRetryWait(); goto loop_1; } } while (0);
}

void TitleAfsOpenRetry(s32 arg0, s32 arg1) {
    unsigned int new_var;
    new_var = 1;
    loop_1:
    if (afsOpen(arg0, arg1) == 0) {
        if (TitleSoftResetRequested() == new_var) {
            TitleSoftReset();
        }
        TitleRetryWait();
        goto loop_1;
    }
}
