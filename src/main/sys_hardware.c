/* The PS2 hardware: interrupts, sound output, random numbers, start-up. */
#include "common.h"

extern s32 rand();
extern void *memset(void *, s32, u32);
extern void ChangeThreadPriority(s32, s32);
extern s32 GetThreadId(void);
extern void syMallocSetFreeSize(char *);
extern void gsSwapBuffers(void);
extern void gsSwapThreadInit(void);
extern void vifInit(void);
extern void dmaReset(void);
extern void thDrawSystemInit(void);
extern void gsMemInit(void);
extern s32 gsMemAlloc(s32);
extern s32 gsMemAllocTexture(s32, s32, s32);
extern void gsMemMarkPermanent(void);
extern void sceGsResetPath(void);
extern void dbgUiInit(s32, s32, s32, s32);
extern void dbgPointerInit(s32, s32, s32, s32);
extern s32 malloc(char *);
extern void func_0029A410(s32);
extern void iopDelay(void);
extern void printf(const char *, ...);
extern void sdInit(void);
extern s32 movGsPage;
extern char D_003FD510[], D_003FD530[], D_003FD550[];
extern u8 dbgUiPacket[];
extern s32 syMallocFreeSize;
extern u32 gsSwapTimerCount;
extern u32 vifDmaTimerCount;
extern s32 sysShowFrameStats;
extern s32 gsFrameCount;
extern s32 vifPacketWords;
extern s32 thTexManCount;
extern s32 thTexBufferCount;
extern char D_003FD560[];
extern char D_003FD590[];
extern char D_003FD5B0[];
extern char D_003FD5B8[];
extern char D_003FD5D8[];
extern s32 dbgUiUpdate(void *, s32);
extern void vifAddFlusha(void);
extern void vifDirectBegin(void);
extern void vifDirectAddQwords(void *, s32);
extern void vifDirectEnd(void);
extern s32 gsMemGetFree(void);
extern void njPrint(s32, const char *, ...);
extern void njPrintFlush(void);

void func_0025F608(void) {
}

void func_0025F610(void) {
}

void func_0025F618(void) {
}

void sySetImask(void) {
}

void func_0025F628(void) {
}

void sdSetOutputMode(void) {
}

s32 syRand(void) {
    return rand() & 0x7FFF;
}

void dbgMouseRead(void *p) {
    memset(p, 0, 6);
}

void sysInitHardware(void) {
    s32 h;
    s32 a;
    u32 work;

    printf(D_003FD510);
    *(volatile s32 *)0x10000010 = 0x82;
    *(volatile s32 *)0x10000810 = 0x82;
    *(volatile s32 *)0x10000000 = 0;
    *(volatile s32 *)0x10000800 = 0;
    ChangeThreadPriority(GetThreadId(), 2);
    sceGsResetPath();
    dmaReset();
    vifInit();
    gsSwapThreadInit();
    gsMemInit();
    a = gsMemAlloc(0xC00);
    dbgUiInit(0x280, 0x1C0, a, gsMemAlloc(0x200));
    a = gsMemAlloc(0xC0);
    dbgPointerInit(0x280, 0x1C0, a, gsMemAlloc(0x20));
    movGsPage = gsMemAllocTexture(0x10, 0x1C0, 0);
    thDrawSystemInit();
    gsMemMarkPermanent();
    gsSwapBuffers();
    gsSwapBuffers();
    sdInit();
    iopDelay();
    iopDelay();
    iopDelay();
    printf(D_003FD530);
    for (work = 0x2000000; (h = malloc((char *) work)) == 0; work -= 0x400) {
    }
    func_0029A410(h);
    printf(D_003FD550, work);
    syMallocSetFreeSize((char *) work);
}

/* Send the debug text overlay, with the frame's timing figures. */
void videoPktPost(void) {
    s32 size = dbgUiUpdate(dbgUiPacket, 0);
    f32 cpu;
    f32 gpu;

    if (size > 0x1000) {
        printf(D_003FD560);
    }
    vifAddFlusha();
    vifDirectBegin();
    vifDirectAddQwords(dbgUiPacket, size);
    vifDirectEnd();
    cpu = gsSwapTimerCount * 100.0f / 9765.625f;
    gpu = vifDmaTimerCount * 100.0f / 9765.625f;
    if (sysShowFrameStats != 0) {
        njPrint(0x240002, D_003FD590, gsFrameCount, syMallocFreeSize / 1024, gsMemGetFree());
        njPrint(0x480002, D_003FD5B0, thTexManCount);
        njPrint(0x240003, D_003FD5B8, cpu, gpu, (0x80000 - vifPacketWords) / 256);
        njPrint(0x470003, D_003FD5D8, thTexBufferCount);
    }
    njPrintFlush();
}
