#include "common.h"

/* G: 8 */

extern void sceSifInitRpc(s32);
extern s32 printf(const char *, ...);
extern s32 sceCdInit(s32);
extern s32 sceCdMmode(s32);
extern s32 sceSifRebootIop(const char *);
extern s32 sceSifSyncIop(void);
extern void func_002A8E80(void);
extern void func_002A9248(void);
extern void func_002A83D8(void);
extern void iopLoadModule(const char *path);
extern void iopDelay(void);
extern s32 iopBindDriver(void);
extern void SifSetDChain(void);
extern u8 D_00DBD180[];
extern u8 D_003EAB00[0x8000];
extern u8 *D_004017B4;
extern u32 *D_0040179C;
extern s32 D_004017A0;
extern s32 D_004017A4;
extern s32 D_004017A8;
extern s32 D_004017AC;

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
    func_002A8E80();
    func_002A9248();
    sceCdInit(0);
    sceCdMmode(2);
    func_002A83D8();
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
    D_004017B4 = D_00DBD180;
    for (i = 0; i < 0x8000; i++) {
        D_003EAB00[i] = 0;
    }
    D_0040179C = (u32 *) 0x20107000;
    do {
        for (i = 0x1F3; i >= 0; i--) {
        }
    } while (*(volatile u32 *) 0x20107000 != 0x5A5AA5A5);
    for (i = 0x1F3; i >= 0; i--) {
    }
    {
        s32 *answer = (s32 *) D_0040179C;

        D_004017A4 = answer[1];
        D_004017A8 = answer[3];
        D_004017AC = answer[5];
    }
    D_004017A0 = 0x20107100;
    SifSetDChain();
}
