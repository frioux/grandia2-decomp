/* Reading the battle's data files and the entries of their archives. */
#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern void *btlReadFile;
/* the stream, while a read runs */
extern void *btlReadBuffer;
extern s32 btlReadRetryWait;
extern s32 btlAbortStatus;
extern void *BattleAlloc(s32 size);
extern s32 btlReadSectors;
extern s32 btlArchiveBuffer;
extern s32 btlArchiveCount;
extern s32 btlArchiveBufferUsed;

void BtlFileInit(void) {
    btlReadFile = 0;
    btlReadBuffer = 0;
    btlReadRetryWait = 0;
}

void BtlFileReadBeginStub(void) {
}

void BtlFileReadWaitStub(void) {
}

/* reads a whole file, trying again until it works; allocates without a buffer */
void *BtlFileLoad(s32 *name, void *buffer) {
    s32 sectors;
    s32 status;
    btlReadFile = 0;
    do {
        BtlFileReadBeginStub();
        if (btlAbortStatus < 0) {
            return 0;
        }
        btlReadFile = afsOpenByName(name, 0);
    }
    while (btlReadFile == 0);
    sectors = afsGetSectors(btlReadFile);
    if (sectors <= 0) {
        afsClose(btlReadFile);
        btlReadFile = 0;
    } else {
        if (buffer == 0) {
            buffer = BattleAlloc(sectors << 11);
        }
        afsRead(btlReadFile, sectors, buffer);
        do {
            status = afsGetState(btlReadFile);
            BtlFileReadWaitStub();
            if (btlAbortStatus < 0) {
                return 0;
            }
            if (status != 2) {
                if (status == 3) {
                    break;
                }
                BtlFileReadBeginStub();
                if (btlAbortStatus < 0) {
                    return 0;
                }
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                afsRead(btlReadFile, sectors, buffer);
            }
        }
        while (status != 3);
        afsClose(btlReadFile);
        btlReadFile = 0;
        /* no-op pair: only its effect on register allocation matches the disc */
        buffer++;
        buffer--;
    }
    return buffer;
}

/* the same for an entry of an archive */
void *ArchiveRead(s32 archive, s32 entry, void *buffer) {
    s32 sectors;
    s32 status;
    btlReadFile = 0;
    do {
        BtlFileReadBeginStub();
        if (btlAbortStatus < 0) {
            return 0;
        }
        btlReadFile = (*((void *(**)(s32, s32)) afsOpenSlot))(archive, entry);
    }
    while (btlReadFile == 0);
    sectors = afsGetSectors(btlReadFile);
    if (sectors <= 0) {
        afsClose(btlReadFile);
        btlReadFile = 0;
    } else {
        if (buffer == 0) {
            buffer = BattleAlloc(sectors << 11);
        }
        afsRead(btlReadFile, sectors, buffer);
        do {
            status = afsGetState(btlReadFile);
            BtlFileReadWaitStub();
            if (btlAbortStatus < 0) {
                return 0;
            }
            if (status != 2) {
                if (status == 3) {
                    break;
                }
                BtlFileReadBeginStub();
                if (btlAbortStatus < 0) {
                    return 0;
                }
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                njWaitVSync();
                afsRead(btlReadFile, sectors, buffer);
            }
        }
        while (status != 3);
        afsClose(btlReadFile);
        btlReadFile = 0;
        /* no-op pair: only its effect on register allocation matches the disc */
        buffer++;
        buffer--;
    }
    return buffer;
}

/* the same a step a frame: returns the buffer once the entry is in it */
void *ArchiveReadAsync(s32 archive, s32 entry, void *buffer) {
    s32 status;

    if (btlAbortStatus >= 0) {
        if (btlReadFile == 0) {
            btlReadFile = (*(void *(**)(s32, s32))afsOpenSlot)(archive, entry);
            btlReadSectors = 0;
        } else if (btlReadSectors <= 0) {
            btlReadSectors = afsGetSectors(btlReadFile);
            if (btlReadSectors > 0) {
                if (buffer == 0) {
                    buffer = btlReadBuffer = BattleAlloc(btlReadSectors << 11);
                }
                afsRead(btlReadFile, btlReadSectors, buffer);
            }
        } else if (btlReadRetryWait > 0) {
            btlReadRetryWait--;
            return 0;
        } else {
            status = afsGetState(btlReadFile);
            if (buffer == 0) {
                buffer = btlReadBuffer;
            }
            if (status != 2) {
                if (status == 3) {
                    afsClose(btlReadFile);
                    btlReadFile = 0;
                    return buffer;
                }
                BtlFileReadBeginStub();
                if (btlAbortStatus >= 0) {
                    afsRead(btlReadFile, btlReadSectors, buffer);
                    btlReadRetryWait = 10;
                }
            }
        }
    }
    return 0;
}

/* loads the directory of an archive after the last one; returns its number */
s32 ArchiveOpen(s32 name, s32 files) {
    s32 index;
    s32 used;

    afsLoadPartition(btlArchiveCount, name, btlArchiveBuffer + btlArchiveBufferUsed, files);
    used = btlArchiveBufferUsed + afsGetPartitionState(btlArchiveCount);
    index = btlArchiveCount;
    btlArchiveCount = index + 1;
    btlArchiveBufferUsed = used;
    return index;
}
