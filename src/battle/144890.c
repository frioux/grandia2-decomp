#include "common.h"
#include "slots.h"

extern void *btlReadFile;
extern s32 D_00161884;
extern void func_00144880(void);
extern void func_00144888(void);
extern void *func_0010F410(s32 size);

void *func_00144890(s32 *name, void *buffer) {
    s32 sectors;
    s32 status;
    btlReadFile = 0;
    do {
        func_00144880();
        if (D_00161884 < 0) {
            return 0;
        }
        btlReadFile = func_002522D8(name, 0);
    }
    while (btlReadFile == 0);
    sectors = func_00251FD8(btlReadFile);
    if (sectors <= 0) {
        func_00251F70(btlReadFile);
        btlReadFile = 0;
    } else {
        if (buffer == 0) {
            buffer = func_0010F410(sectors << 11);
        }
        func_00252610(btlReadFile, sectors, buffer);
        do {
            status = func_00252010(btlReadFile);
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
                func_00252610(btlReadFile, sectors, buffer);
            }
        }
        while (status != 3);
        func_00251F70(btlReadFile);
        btlReadFile = 0;
        /* no-op pair: only its effect on register allocation matches the disc */
        buffer++;
        buffer--;
    }
    return buffer;
}
