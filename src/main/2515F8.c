#include "common.h"

extern s32 D_002AF3A0;

void func_002515F8(s32 value) {
    D_002AF3A0 = value;
}

extern void vmsLcdUpdateBoot(void);
extern void sysWarningInit(void);
extern void sysWarningExit(void);
extern s32 sysWarningStep(void);
extern void sysWarningTextInit(void);
extern void sysWarningTextFree(void);
extern void sysDrawFontString(void *, s32, s32);
extern s32 gdFsGetDrvStat(void);
extern void func_00255678(void);
extern void njWaitVSync(void);
extern void syBtExit(void);
extern s32 sysWarningMode;
extern char D_003FAA68[], D_003FAA90[], D_003FAAB8[], D_003FAAD8[];

s32 sysWarningScreen(s32 mode) {
    s32 choice;

    sysWarningMode = mode;
    sysWarningInit();
    sysWarningTextInit();
    if (mode == 0) {
        sysDrawFontString(D_003FAA68, 0x80, 0x80);
        sysDrawFontString(D_003FAA90, 0x80, 0xA0);
        sysDrawFontString(D_003FAAB8, 0x80, 0xE0);
    } else {
        sysDrawFontString(D_003FAAD8, 0x80, 0x80);
        sysDrawFontString(D_003FAAB8, 0x80, 0xE0);
    }
    while (1) {
        choice = sysWarningStep();
        njWaitVSync();
        vmsLcdUpdateBoot();
        if (choice == -1) {
            break;
        }
        if (choice == -2) {
            break;
        }
        choice = gdFsGetDrvStat();
        if (choice == 6 || choice == 0) {
            func_00255678();
        }
        if (choice == 6) {
            choice = -2;
            break;
        }
        choice = -2;
    }
    sysWarningTextFree();
    if (choice == -1) {
        choice = 0;
    }
    sysWarningExit();
    if (sysWarningMode == 1) {
        syBtExit();
    }
    return choice;
}
