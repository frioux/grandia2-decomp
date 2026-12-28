#pragma nosched
#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 sound;
    void *source;
    s32 unkC;
} Request;

#define fileOpen (*(void *(**)(s32, s32))func_00252480Slot)
#define memAllocFn (*(void *(**)(s32))memAllocSlot)

static inline void sendBank(s32 sound, void *source) {
    Request r;

    r.source = source;
    r.unk0 = 0;
    r.sound = sound;
    r.unkC = 0;
    (*(s32 (**)(Request *))sdLoadBankSlot)(&r);
    sdFlush();
}

/* Reads the common sound bank (file 0x82) and hands it to the driver. */
void func_0019C808(void) {
    void *file;
    s32 size;
    void *buffer;
    s32 state;

    do {
        file = fileOpen(0x82, 0);
    } while (file == 0);
    size = func_00251FD8(file);
    buffer = memAllocFn(size << 11);
    do {
        func_00252610(file, size, buffer);
        do {
            state = func_00252010(file);
        } while (state == 2);
    } while (state != 3);
    func_00251F70(file);
    sendBank(*(s16 *)buffer, buffer);
    memFree(buffer);
}
