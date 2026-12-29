#include "common.h"

extern void sysSystemExit();
extern void syBtExit();
extern s32 sysProgramNumber;
extern char D_003FA8C0[];
extern char D_003FA8D0[];
extern void __main(void);
extern void sysInitHardware(void);
extern void sysUserInit(void);
extern void sysInitSlotTables(void);
extern void sysIniReadSettings(void);
extern void sysInputInit(void);
extern void checkSaveArea(void);
extern u32 LoadProgram(s32, s32);
extern void njPrintC(s32, char *);
extern void sysUserExit(void);
extern int printf(const char *, ...);

void sysUserExit(void) {
    sysSystemExit();
    syBtExit();
}

void func_002505B8(void) {
    u32 arg = 0;

    __main();
    sysInitHardware();
    printf(D_003FA8C0);
    sysUserInit();
    sysInitSlotTables();
    sysIniReadSettings();
    sysInputInit();
    checkSaveArea();
    while (sysProgramNumber < 0x10) {
        arg = LoadProgram(sysProgramNumber, arg);
        sysProgramNumber = arg & 0xFFFF;
        arg >>= 16;
        if (arg == 0xFFFF) {
            njPrintC(0x20002, D_003FA8D0);
            break;
        }
    }
    sysUserExit();
}
