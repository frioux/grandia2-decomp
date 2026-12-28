#include "common.h"

extern s32 func_0029BA38();

void func_0025F608(void) {
}

void func_0025F610(void) {
}

void func_0025F618(void) {
}

void func_0025F620(void) {
}

void func_0025F628(void) {
}

void func_0025F630(void) {
}

s32 func_0025F638(void) {
    return func_0029BA38() & 0x7FFF;
}

extern void *memset(void *, s32, u32);
void func_0025F658(void *p) {
    memset(p, 0, 6);
}

extern void ChangeThreadPriority(s32, s32);
extern s32 GetThreadId(void);
extern void func_0025EE00(char *);
extern void func_0025FBB0(void);
extern void func_00260238(void);
extern void func_00260EC8(void);
extern void func_002610E0(void);
extern void func_0026A730(void);
extern void func_00270858(void);
extern s32 func_00270948(s32);
extern s32 func_00270A58(s32, s32, s32);
extern void func_00270D20(void);
extern void func_00285720(void);
extern void func_00290408(s32, s32, s32, s32);
extern void func_002915D8(s32, s32, s32, s32);
extern s32 func_0029A3E8(char *);
extern void func_0029A410(s32);
extern void iopDelay(void);
extern void printf(const char *, ...);
extern void sdInit(void);
extern s32 D_002E6AEC;
extern char D_003FD510[], D_003FD530[], D_003FD550[];

void func_0025F668(void) {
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
    func_002610E0();
    func_00260EC8();
    func_00260238();
    func_00270858();
    a = func_00270948(0xC00);
    func_00290408(0x280, 0x1C0, a, func_00270948(0x200));
    a = func_00270948(0xC0);
    func_002915D8(0x280, 0x1C0, a, func_00270948(0x20));
    D_002E6AEC = func_00270A58(0x10, 0x1C0, 0);
    func_0026A730();
    func_00270D20();
    func_0025FBB0();
    func_0025FBB0();
    sdInit();
    iopDelay();
    iopDelay();
    iopDelay();
    printf(D_003FD530);
    for (work = 0x2000000; (h = func_0029A3E8((char *) work)) == 0; work -= 0x400) {
    }
    func_0029A410(h);
    printf(D_003FD550, work);
    func_0025EE00((char *) work);
}
