#include "common.h"

extern char vmsLcdBootImage[];
extern void vmsLcdUpdate(char *);

void vmsLcdUpdateBoot(void) {
    vmsLcdUpdate(vmsLcdBootImage);
}

void sysDiscErrorStub(void) {
}

extern volatile s32 sysBootVsyncCount;

void sysBootVsyncHandler(void) {
    sysBootVsyncCount++;
}
