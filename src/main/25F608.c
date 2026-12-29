#include "common.h"

extern s32 func_0029BA38();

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

void func_0025F630(void) {
}

s32 syRand(void) {
    return func_0029BA38() & 0x7FFF;
}

extern void *memset(void *, s32, u32);
void func_0025F658(void *p) {
    memset(p, 0, 6);
}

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
extern void func_00285720(void);
extern void dbgUiInit(s32, s32, s32, s32);
extern void dbgPointerInit(s32, s32, s32, s32);
extern s32 func_0029A3E8(char *);
extern void func_0029A410(s32);
extern void iopDelay(void);
extern void printf(const char *, ...);
extern void sdInit(void);
extern s32 movGsPage;
extern char D_003FD510[], D_003FD530[], D_003FD550[];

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
    func_00285720();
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
    for (work = 0x2000000; (h = func_0029A3E8((char *) work)) == 0; work -= 0x400) {
    }
    func_0029A410(h);
    printf(D_003FD550, work);
    syMallocSetFreeSize((char *) work);
}
