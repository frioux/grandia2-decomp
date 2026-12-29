#include "common.h"
#include "slots.h"

extern s32 EndingSoftResetRequested(void);
extern void EndingSoftReset(void);

void EndingGdFsOpen(void) {
    gdFsOpen();
}

s32 EndingGdFsChangeDirRetry(s32 a) {
    for (;;) {
        if ((*(s32 (**)(s32))gdFsChangeDirSlot)(a) == 0) {
            return 0;
        }
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
    }
}
