#pragma nosched
#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 sound;
    void *source;
    s32 unkC;
} Request;

#define fileOpen (*(void *(**)(s32, s32))afsOpenSlot)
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
void SndLoadCommonBank(void) {
    void *file;
    s32 size;
    void *buffer;
    s32 state;

    do {
        file = fileOpen(0x82, 0);
    } while (file == 0);
    size = afsGetSectors(file);
    buffer = memAllocFn(size << 11);
    do {
        afsRead(file, size, buffer);
        do {
            state = afsGetState(file);
        } while (state == 2);
    } while (state != 3);
    afsClose(file);
    sendBank(*(s16 *)buffer, buffer);
    memFree(buffer);
}
