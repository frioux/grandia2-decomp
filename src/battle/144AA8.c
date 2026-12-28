#include "common.h"
#include "slots.h"

extern void *D_00161870;
extern s32 D_00161884;
extern void func_00144880(void);
extern void func_00144888(void);
extern void *func_0010F410(s32 size);

void *ArchiveRead(s32 archive, s32 entry, void *buffer) {
    s32 sectors;
    s32 status;
    D_00161870 = 0;
    do {
        func_00144880();
        if (D_00161884 < 0) {
            return 0;
        }
        D_00161870 = (*((void *(**)(s32, s32)) func_00252480Slot))(archive, entry);
    }
    while (D_00161870 == 0);
    sectors = func_00251FD8(D_00161870);
    if (sectors <= 0) {
        func_00251F70(D_00161870);
        D_00161870 = 0;
    } else {
        if (buffer == 0) {
            buffer = func_0010F410(sectors << 11);
        }
        func_00252610(D_00161870, sectors, buffer);
        do {
            status = func_00252010(D_00161870);
            func_00144888();
            if (D_00161884 < 0) {
                return 0;
            }
            if (status != 2) {
                if (status == 3) {
                    break;
                }
                func_00144880();
                if (D_00161884 < 0) {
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
                func_00252610(D_00161870, sectors, buffer);
            }
        }
        while (status != 3);
        func_00251F70(D_00161870);
        D_00161870 = 0;
        /* no-op pair: only its effect on register allocation matches the disc */
        buffer++;
        buffer--;
    }
    return buffer;
}
