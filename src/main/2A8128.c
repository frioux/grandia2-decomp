/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void *sceSifGetNextRequest(void *queue);
extern void sceSifExecRequest(void *server);
extern void SleepThread(void);

void sceSifRpcLoop(void *queue) {
    void *server;

    while (1) {
        while ((server = sceSifGetNextRequest(queue)) != 0) {
            sceSifExecRequest(server);
        }
        SleepThread();
    }
}

extern s32 _sceFsFdTable[];

s32 *_sceFsAllocFd(void) {
    s32 *packet;
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
    for (packet = _sceFsFdTable; packet < _sceFsFdTable + 0x40; packet += 4) {
        if (packet[1] == 0) {
            packet[1] = 0x10000000;
            __asm__ volatile("ei");
            return packet;
        }
    }
    __asm__ volatile("ei");
    return 0;
}
