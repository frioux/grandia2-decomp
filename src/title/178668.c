#include "common.h"
#include "slots.h"

extern void TitleInit();
extern s32 TitleShutdown();
extern s32 TitleMenuUpdate();
extern s32 func_001860A0();
extern s32 gTitleIdleFrames;
extern s32 gTitleResult;
extern volatile s32 gTitleVsyncCount;
extern s32 gTitleSaveData;

s32 TitleMain(s32 a, s32 b) {
    s32 done;

    func_001860A0();
    (*(s32 (**)(char *))scePrintfSlot)(STR_0018CA80);
    
    (*(s32 (**)(s32))njSetBorderColorSlot)(0);

    gTitleResult = a;
    gTitleSaveData = b;
    TitleInit();
    gTitleIdleFrames = 0;
    do {
        gTitleVsyncCount = 0;
        done = TitleMenuUpdate();
        sdUpdate();
        if (gTitleVsyncCount == 0 && gTitleVsyncCount == 0) {
            do {
            } while (gTitleVsyncCount == 0);
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    } while (done == 0);
    TitleShutdown();
    return gTitleResult;
}
