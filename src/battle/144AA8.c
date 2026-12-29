#include "common.h"
#include "slots.h"

extern void *btlReadFile;
extern s32 btlAbortStatus;
extern void func_00144880(void);
extern void func_00144888(void);
extern void *BattleAlloc(s32 size);

void *ArchiveRead(s32 archive, s32 entry, void *buffer) {
    s32 sectors;
    s32 status;
    btlReadFile = 0;
    do {
        func_00144880();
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
            func_00144888();
            if (btlAbortStatus < 0) {
                return 0;
            }
            if (status != 2) {
                if (status == 3) {
                    break;
                }
                func_00144880();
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
