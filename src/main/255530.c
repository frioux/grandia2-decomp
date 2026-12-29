#include "common.h"

void func_00255530(void) {
}

typedef struct  {
    s32 unk0;
    s32 handle;
    u8 pad8[0x10];
    s32 done;
    s32 total;
    u8 pad20[0x30];
    s16 state;
} File;
extern volatile s32 gdFsReading;
extern s32 fsRead(s32 handle, s32 sectors);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern void iopBusyWait(void);
extern void iopUpdate(void);
extern void FlushCache(s32);

s32 gdFsRead(File *file, s32 sectors, u8 *out) {
    s32 got;
    u8 *at;
    s32 n;
    while (fsRead(file->handle, sectors) != 0) {
        iopBusyWait();
        iopUpdate();
    }
    file->total = sectors;
    file->done = 0;
    file->state = 4;
    gdFsReading = 1;
    at = out;
    for (got = 0; got < sectors;) {
        iopBusyWait();
        iopUpdate();
        n = fsAvailable(file->handle, 0);
        if (n != 0) {
            FlushCache(0);
            while (fsTransfer(file->handle, at, n) != n) {
                iopBusyWait();
                iopUpdate();
            }
            file->done += n;
            got += n;
            at += n << 11;
        }
    }
    gdFsReading = 0;
    file->state = 0;
    return 0;
}
