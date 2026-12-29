/*
 * The program's wrappers round the disc functions (the title's are system.c
 * too, and wait between retries).
 */
#include "common.h"
#include "slots.h"

extern s32 gEndingAfsReadFile;
extern s32 gEndingAfsReadBuffer;
extern s32 gEndingAfsReadSectors;

extern s32 EndingSoftResetRequested(void);
extern void EndingSoftReset(void);

void EndingAfsLoadPartitionRetry(s32 partition, s32 name, s32 work, s32 area) {
    while (1) {
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
        if (!afsLoadPartition(partition, name, work, area)) {
            return;
        }
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
    }
}

void EndingAfsOpenRetry(s32 partition, s32 file) {
    while (afsOpen(partition, file) == 0) {
    }
}

void EndingAfsReadStart(s32 file, s32 sectors, s32 buffer) {
    gEndingAfsReadFile = file;
    gEndingAfsReadSectors = sectors;
    gEndingAfsReadBuffer = buffer;
    (*(s32 (**)(s32, s32, s32))afsReadSlot)(gEndingAfsReadFile, gEndingAfsReadSectors, gEndingAfsReadBuffer);
}

/* the state of the read; starts it again after an error and returns 2 */
s32 EndingAfsGetState(s32 file) {
    s32 state = (*(s32 (**)(void))afsGetStateSlot)();

    if (EndingSoftResetRequested() == 1) {
        EndingSoftReset();
    }
    if (state == 1 || state == 4) {
        (*(s32 (**)(s32, s32, s32))afsReadSlot)(file, gEndingAfsReadSectors, gEndingAfsReadBuffer);
        return 2;
    }
    return state;
}

s32 EndingGdFsRead(s32 file, s32 sectors, s32 buffer) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
    }
    result = gdFsRead(file, sectors, buffer);
    if (result != 0) {
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
        return result;
    }
    return 0;
}

/* passes its arguments on to gdFsOpen */
void EndingGdFsOpen(void) {
    gdFsOpen();
}

s32 EndingGdFsChangeDirRetry(s32 name) {
    for (;;) {
        if ((*(s32 (**)(s32))gdFsChangeDirSlot)(name) == 0) {
            return 0;
        }
        if (EndingSoftResetRequested() == 1) {
            EndingSoftReset();
        }
    }
}
