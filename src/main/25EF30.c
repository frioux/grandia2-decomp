#include "common.h"

extern s32 syCfgSoundMode;
extern void sdControl(s32, s32 *);
extern s32 D_40DAC0;

s32 syCblCheckBroadcast(void) {
    return 0;
}

void func_0025EF38(void) {
}

s32 syCblCheckCable(void) {
    return 0x3;
}

s32 syCfgExit(void) {
    return 0;
}

void func_0025EF50(void) {
}

void func_0025EF58(void) {
}

void func_0025EF60(void) {
}

void func_0025EF68(void) {
}

void func_0025EF70(void) {
}

s32 syCfgGetSoundMode(s32 *arg0) {
    *arg0 = syCfgSoundMode;
    return 0;
}

s32 syCfgInit(s32 arg0) {
    return (arg0 != 0) ? 0 : -1;
}

s32 syCfgSetSoundMode(s32 arg0) {
    D_40DAC0 = arg0 == 1;
    sdControl(0x100, &D_40DAC0);
    syCfgSoundMode = arg0;
    return 0;
}
