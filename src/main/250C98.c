#include "common.h"

extern s32 gdFsInit(s32, s32, s32, s32);
extern void njInitSystem(s32, s32, s32);
extern void pdInitPeripheral(s32, s32 *, s32 *);
extern void syHwInit();
extern void syHwInit2();
extern void syMallocInit(s32, s32, s32);
extern void syRtcInit();
extern void sySetImask(s32);
extern s32 pdPeripheralWork;
extern s32 pdPeripheralWork2;
extern s32 sysCacheWorkRaw;
extern s32 sysStackWorkRaw;
extern s32 D_002E6E70;

void sysSystemInit(s32 arg0, s32 arg1, s32 arg2) {
    /* from the permuter: the two buffer addresses have to be held in variables */
    int new_var2;
    int new_var;
    sySetImask(0xF);
    syHwInit();
    syMallocInit(0x8C400020, ((D_002E6E70 & 0xE0000000) | 0x0CFF0000) + 0x73BFFFE0, 0x0CFF0000);
    njInitSystem(arg0, arg1, arg2);
    syHwInit2();
    pdInitPeripheral(0, &pdPeripheralWork, &pdPeripheralWork2);
    syRtcInit();
    sySetImask(0);
    new_var = (((s32) (&sysCacheWorkRaw)) & 0xFFFFFFE0) + 0x20;
    new_var2 = ((s32) (&sysStackWorkRaw)) & 0xFFFFFFE0;
    do {
    }
    while (gdFsInit(0x10, new_var, 0x800, new_var2 + 0x20) != 0);
}
