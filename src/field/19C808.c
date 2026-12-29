#include "common.h"
#include "field_msg.h"
#include "slots.h"

#define fileOpen (*(void *(**)(s32, s32))afsOpenSlot)
#define memAllocFn (*(void *(**)(s32))memAllocSlot)

/* Reads the common sound bank (file 0x82) and hands it to the driver. */
void SndLoadCommonBank(void) {
    void *file;
    s32 size;
    s16 *buffer;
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
    SndSendBank(buffer);
    memFree(buffer);
}
