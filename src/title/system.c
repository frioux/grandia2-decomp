/*
 * The program's wrappers round the disc and memory functions: each waits or
 * retries while the drive has trouble, and lets the soft reset through.
 */
#include "common.h"
#include "slots.h"

extern s32 gTitleAfsState;
extern s32 gTitleAfsReadBuffer;
extern s32 gTitleAfsReadSectors;
extern s32 gTitleAfsReadFile;
extern s8 gTitleDebugPrintFlags;
extern s8 gTitleDebugMode;

extern s32 TitleSoftResetRequested(void);
extern void TitleSoftReset(void);
extern s32 TitleRetryWait(void);

/* gdFsChangeDir's and afsGetState's codes */
#define GDFS_ERR_DRIVE_OPEN (-0x17)
#define GDFS_ERR_NO_DISC (-0x1D)
#define AFS_STATE_ERROR 4
#define AFS_STATE_STOPPED 1

void TitleAfsLoadPartitionRetry(s32 partition, s32 name, s32 work, s32 area) {
    /* matching quirk: the loop is a goto inside a do-while(0) */
    do {
    retry:
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
        if (afsLoadPartition(partition, name, work, area) != 0) {
            if (TitleSoftResetRequested() == 1) {
                TitleSoftReset();
            }
            TitleRetryWait();
            goto retry;
        }
    } while (0);
}

void TitleAfsOpenRetry(s32 partition, s32 file) {
    u32 one = 1; /* matching quirk, as is the goto */

retry:
    if (afsOpen(partition, file) == 0) {
        if (TitleSoftResetRequested() == one) {
            TitleSoftReset();
        }
        TitleRetryWait();
        goto retry;
    }
}

void TitleAfsReadStart(s32 file, s32 sectors, s32 buffer) {
    gTitleAfsReadFile = file;
    gTitleAfsReadSectors = sectors;
    gTitleAfsReadBuffer = buffer;
    (*(s32 (**)(s32, s32, s32))afsReadSlot)(gTitleAfsReadFile, gTitleAfsReadSectors, gTitleAfsReadBuffer);
}

/* the state of the read; starts it again after an error and returns 2 */
s32 TitleAfsGetState(s32 file) {
    s32 one = 1; /* matching quirk */

    gTitleAfsState = (*(s32 (**)())afsGetStateSlot)(file);
    if (TitleSoftResetRequested() == one) {
        TitleSoftReset();
    }
    if (gTitleAfsState == AFS_STATE_STOPPED || gTitleAfsState == AFS_STATE_ERROR) {
        TitleRetryWait();
        (*(s32 (**)(s32, s32, s32))afsReadSlot)(file, gTitleAfsReadSectors, gTitleAfsReadBuffer);
        return 2;
    }
    return gTitleAfsState;
}

s32 TitleGdFsRead(s32 file, s32 sectors, s32 buffer) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
    }
    result = gdFsRead(file, sectors, buffer);
    if (result != 0) {
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
        return result;
    }
    return 0;
}

/* passes its arguments on to gdFsOpen */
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
        case GDFS_ERR_DRIVE_OPEN:
        case GDFS_ERR_NO_DISC:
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

/* passes its argument, the size, on to memAlloc */
void TitleHeapAlloc(void) {
    (*(void (**)(void))memAllocSlot)();
}

/* passes its argument, the block, on to memFree */
void TitleHeapFree(void) {
    (*(void (**)(void))memFreeSlot)();
}

s32 TitleGetDebugPrintFlags(void) {
    return gTitleDebugPrintFlags;
}

void TitleSetDebugPrintFlags(s8 value) {
    gTitleDebugPrintFlags = value;
}

s8 TitleIsDebugMode(void) {
    return gTitleDebugMode;
}
