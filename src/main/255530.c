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
extern volatile s32 D_0040A6CC;
extern s32 fsRead(s32 handle, s32 sectors);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern void func_00279E00(void);
extern void iopUpdate(void);
extern void FlushCache(s32);

s32 func_00255538(File *file, s32 sectors, u8 *out) {
    s32 got;
    u8 *at;
    s32 n;
    while (fsRead(file->handle, sectors) != 0) {
        func_00279E00();
        iopUpdate();
    }
    file->total = sectors;
    file->done = 0;
    file->state = 4;
    D_0040A6CC = 1;
    at = out;
    for (got = 0; got < sectors;) {
        func_00279E00();
        iopUpdate();
        n = fsAvailable(file->handle, 0);
        if (n != 0) {
            FlushCache(0);
            while (fsTransfer(file->handle, at, n) != n) {
                func_00279E00();
                iopUpdate();
            }
            file->done += n;
            got += n;
            at += n << 11;
        }
    }
    D_0040A6CC = 0;
    file->state = 0;
    return 0;
}
