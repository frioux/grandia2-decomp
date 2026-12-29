#include "common.h"
#include "slots.h"

extern u16 gLogoNumber;
extern s32 gLogoHoldFrames;
extern s32 gLogoArg;
extern void __main(void);
extern void LogoLoad(void);
extern s32 LogoUpdate(void);
extern void LogoRelease(void);

s32 CopylogoMain(s32 arg0) {
    s32 result;

    __main();
    gLogoArg = arg0;
    gLogoNumber = arg0;
    gLogoHoldFrames = 0xF0;
    LogoLoad();
    do {
        result = LogoUpdate();
        njWaitVSync();
        if (result == -2) {
            syBtExit();
        }
    } while (result == 0);
    LogoRelease();
    return 0x10004;
}
