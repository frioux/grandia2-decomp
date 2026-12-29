#include "common.h"

extern s32 gEndingVsyncCount;
extern s32 gEndingVsyncTotal;

void EndingSoftReset(void) {
}

void EndingVsyncCallback(void) {
    gEndingVsyncCount += 1;
    gEndingVsyncTotal += 1;
}
