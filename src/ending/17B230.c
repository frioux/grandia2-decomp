#include "common.h"
#include "slots.h"

extern s32 gEndingAfsReadFile;
extern s32 gEndingAfsReadBuffer;
extern s32 gEndingAfsReadSectors;
extern s32 EndingSoftResetRequested(void);
extern void EndingSoftReset(void);

void EndingAfsOpenRetry(s32 arg0, s32 arg1) {
    do {

    } while (afsOpen(arg0, arg1) == 0);
}

void EndingAfsReadStart(s32 a, s32 b, s32 c) {
    gEndingAfsReadFile = a;
    gEndingAfsReadSectors = b;
    gEndingAfsReadBuffer = c;
    (*(s32 (**)(s32, s32, s32))afsReadSlot)(gEndingAfsReadFile, gEndingAfsReadSectors, gEndingAfsReadBuffer);
}

s32 EndingAfsGetState(s32 a) {
    s32 mode = (*(s32 (**)(void))afsGetStateSlot)();

    if (EndingSoftResetRequested() == 1) {
        EndingSoftReset();
    }
    if (mode == 1 || mode == 4) {
        (*(s32 (**)(s32, s32, s32))afsReadSlot)(a, gEndingAfsReadSectors, gEndingAfsReadBuffer);
        return 2;
    }
    return mode;
}

s32 EndingGdFsRead(s32 a, s32 b, s32 c) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
    }
    result = gdFsRead(a, b, c);
    if (result != 0) {
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
        return result;
    }
    return 0;
}
