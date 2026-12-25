#include "common.h"

extern char D_003FD098[];
extern void func_002A6A80(char *);
extern char D_003FD0B0[];

void func_0025D3F8(void) {
}

void njSetTexturePath(void) {
    func_002A6A80(D_003FD098);
}

void njSetUserLight(void) {
    func_002A6A80(D_003FD0B0);
}

extern void (*D_0040B844)(void);
extern s32 D_0040B848;
extern void func_00256BC0(void);
extern s32 func_002A4740(s32, void (*)(void), s32);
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
s32 func_0025D420(void (*handler)(void)) {
    if (handler != 0) {
        disable();
        if (D_0040B844 == 0) {
            D_0040B848 = func_002A4740(2, func_00256BC0, 0);
        }
        D_0040B844 = handler;
        __asm__ volatile("ei");
    } else {
        disable();
        RemoveIntcHandler(2, D_0040B848);
        D_0040B844 = 0;
        D_0040B848 = -1;
        __asm__ volatile("ei");
    }
}
