#pragma nosched
#include "common.h"

/* PARKED at score 40 under `#pragma nosched`: the last two stores of the bank request are in the other order. */

typedef struct {
    s32 unk0;
    s32 sound;
    void *source;
    s32 unkC;
} Request;

#define fileOpen (*(void *(**)(s32, s32))0x100038)
#define fileSectors (*(s32 (**)(void *))0x100018)
#define fileRead (*(void (**)(void *, s32, void *))0x10003C)
#define fileState (*(s32 (**)(void *))0x100028)
#define fileClose (*(void (**)(void *))0x100004)
#define memAlloc (*(void *(**)(s32))0x1017A8)
#define memFree (*(void (**)(void *))0x101798)

static inline void sendBank(s32 sound, void *source) {
    Request r;

    r.source = source;
    r.unk0 = 0;
    r.sound = sound;
    r.unkC = 0;
    (*(void (**)(Request *))0x102248)(&r);
    (*(void (**)(void))0x102250)();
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
    size = fileSectors(file);
    buffer = memAlloc(size << 11);
    do {
        fileRead(file, size, buffer);
        do {
            state = fileState(file);
        } while (state == 2);
    } while (state != 3);
    fileClose(file);
    sendBank(*(s16 *)buffer, buffer);
    do {
        memFree(buffer);
    } while (0);
}
