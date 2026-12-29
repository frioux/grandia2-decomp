#include "common.h"
#include "slots.h"

/* Reads an entry of an open archive over several calls: returns the buffer
 * once it is in, else 0. A buffer of 0 allocates one. */
extern void *btlReadFile; /* the stream, while a read runs */
extern void *btlReadBuffer;
extern s32 btlAbortStatus;
extern s32 btlReadSectors; /* sectors */
extern s32 btlReadRetryWait; /* calls to wait before trying again */
extern void func_00144880(void);
extern void *BattleAlloc(s32 size);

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
                func_00144880();
                if (btlAbortStatus >= 0) {
                    afsRead(btlReadFile, btlReadSectors, buffer);
                    btlReadRetryWait = 10;
                }
            }
        }
    }
    return 0;
}
