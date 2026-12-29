#include "common.h"

extern char D_003FD098[];
extern void scePrintf(char *);
extern char D_003FD0B0[];

void func_0025D3F8(void) {
}

void njSetTexturePath(void) {
    scePrintf(D_003FD098);
}

void njSetUserLight(void) {
    scePrintf(D_003FD0B0);
}

extern void (*njVSyncCallback)(void);
extern s32 njVSyncHandlerId;
extern void njVSyncHandler(void);
extern s32 AddIntcHandler(s32, void (*)(void), s32);
extern s32 RemoveIntcHandler(s32, s32);

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

/* int with no value: with void the -1 lands in another register */
s32 njSetVSyncFunction(void (*handler)(void)) {
    if (handler != 0) {
        disable();
        if (njVSyncCallback == 0) {
            njVSyncHandlerId = AddIntcHandler(2, njVSyncHandler, 0);
        }
        njVSyncCallback = handler;
        __asm__ volatile("ei");
    } else {
        disable();
        RemoveIntcHandler(2, njVSyncHandlerId);
        njVSyncCallback = 0;
        njVSyncHandlerId = -1;
        __asm__ volatile("ei");
    }
}
