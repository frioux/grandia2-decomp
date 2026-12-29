#include "common.h"

extern void gdFsExecServer();
extern void pdExecServer();
extern void gsSwapBuffers();
extern void thDrawFrame();
extern s32 njPrintQueueLength;

void njWaitVSync(void) {
    pdExecServer();
    gdFsExecServer();
    thDrawFrame();
    gsSwapBuffers();
    njPrintQueueLength = 0;
}
