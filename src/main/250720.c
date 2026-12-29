#include "common.h"

extern char D_002E6218[];
extern void vmsLcdUpdate(char *);

void vmsLcdUpdateBoot(void) {
    vmsLcdUpdate(D_002E6218);
}

void func_00250730(void) {
}

extern volatile s32 sysBootVsyncCount;

void sysBootVsyncHandler(void) {
    sysBootVsyncCount++;
}
