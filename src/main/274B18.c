#include "common.h"

/* G: 8 */

extern void sceSifInitRpc(s32);
extern s32 printf(const char *, ...);
extern s32 sceCdInit(s32);
extern s32 sceCdMmode(s32);
extern s32 sceSifRebootIop(const char *);
extern s32 sceSifSyncIop(void);
extern void sceSifInitIopHeap(void);
extern void sceSifLoadFileReset(void);
extern void sceFsReset(void);
extern void iopLoadModule(const char *path);
extern void iopDelay(void);
extern s32 iopBindDriver(void);
extern void SifSetDChain(void);
extern u8 sndIopCmdBuf[];
extern u8 sndPcmBuf[0x8000];
extern u8 *sndIopCmdBufPtr;
extern u32 *sndIopHeader;
extern s32 sndIopStatus;
extern s32 sndIopStatusAddr;
extern s32 sndIopCmdAddr;
extern s32 sndIopHeaderWord14;

/* Restart the I/O processor with the sound driver's modules and fetch its addresses. */
void sdInit(void) {
    s32 i;

    sceSifInitRpc(0);
    printf(STR_003FE7E0, 2);
    sceCdInit(0);
    sceCdMmode(2);
    while (sceSifRebootIop(STR_003FE7F8) == 0) {
    }
    while (sceSifSyncIop() == 0) {
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    sceCdInit(0);
    sceCdMmode(2);
    sceFsReset();
    iopLoadModule(STR_003FE818);
    iopLoadModule(STR_003FE838);
    iopLoadModule(STR_003FE858);
    iopLoadModule(STR_003FE878);
    iopLoadModule(STR_003FE898);
    iopLoadModule(STR_003FE8B8);
    for (i = 0x1F3; i >= 0; i--) {
    }
    sceSifInitRpc(0);
    iopDelay();
    iopBindDriver();
    for (i = 0x1F3; i >= 0; i--) {
    }
    sndIopCmdBufPtr = sndIopCmdBuf;
    for (i = 0; i < 0x8000; i++) {
        sndPcmBuf[i] = 0;
    }
    sndIopHeader = (u32 *) 0x20107000;
    do {
        for (i = 0x1F3; i >= 0; i--) {
        }
    } while (*(volatile u32 *) 0x20107000 != 0x5A5AA5A5);
    for (i = 0x1F3; i >= 0; i--) {
    }
    {
        s32 *answer = (s32 *) sndIopHeader;

        sndIopStatusAddr = answer[1];
        sndIopCmdAddr = answer[3];
        sndIopHeaderWord14 = answer[5];
    }
    sndIopStatus = 0x20107100;
    SifSetDChain();
}
