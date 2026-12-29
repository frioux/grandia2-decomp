#include "common.h"
#include "slots.h"

extern s32 TitleSoftResetRequested(void);
extern void TitleSoftReset(void);
extern void TitleRetryWait(void);

void TitleGdFsOpen(void) {
    gdFsOpen();
}

s32 TitleGdFsChangeDirRetry(char *name) {
    s32 i;
    s32 result;

    for (i = 0; i < 0x1F; i++) {
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
        result = gdFsChangeDir(name);
        switch (result) {
        case 0:
            return 0;
        case -0x17:
        case -0x1D:
            TitleSoftReset();
            break;
        }
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
        TitleRetryWait();
    }
    TitleSoftReset();
    NO_TAIL_CALL();
}
