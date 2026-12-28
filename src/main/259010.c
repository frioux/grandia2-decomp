#include "common.h"

extern char D_003FC428[];
extern void scePrintf(char *);
extern s32 njFogEnabled;

void njFlipFrameBuffer(void) {
    scePrintf(D_003FC428);
}

void njFogDisable(void) {
    njFogEnabled = 0;
}

void njFogEnable(void) {
    njFogEnabled = 1;
}
