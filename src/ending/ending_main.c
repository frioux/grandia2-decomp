/* The ending program's entry and main loop. */
#include "common.h"
#include "slots.h"

extern s32 gEndingFrames;
extern s32 gEndingResult;
extern volatile s32 gEndingVsyncCount;

void func_0017E078(void);
void EndingInit(void);
void EndingShutdown(void);
s32 EndingUpdate(void);

/* runs a frame per vertical blank until EndingUpdate says it is done; returns the next program */
s32 EndingMain(void) {
    s32 done;

    func_0017E078();
    njSetBorderColor(0);
    EndingInit();
    gEndingFrames = 0;
    do {
        gEndingVsyncCount = 0;
        done = EndingUpdate();
        if ((gEndingVsyncCount == 0) && (gEndingVsyncCount == 0)) {
            while (gEndingVsyncCount == 0) {
            }
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    } while (done == 0);
    EndingShutdown();
    return gEndingResult;
}
