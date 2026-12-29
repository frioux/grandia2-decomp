#include "common.h"
#include "slots.h"

extern s32 EndingSoftResetRequested(void);
extern void EndingSoftReset(void);

void EndingAfsLoadPartitionRetry(s32 a, s32 b, s32 c, s32 d) {
    while (1) {
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
        if (!afsLoadPartition(a, b, c, d)) {
            return;
        }
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
    }
}
