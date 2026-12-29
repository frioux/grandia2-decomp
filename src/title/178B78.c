#include "common.h"
#include "slots.h"

extern s32 gArchiveDirectory;
extern s32 D_00187AC4;
extern s32 D_00187AC8;
extern s32 D_00187ACC;
extern s32 D_00187AD0;
extern s32 D_00187AD4;
extern s32 D_00187AD8;
extern s32 D_00187ADC;
extern s32 D_00187AE0;
extern s32 D_00187AE4;
extern s32 D_00187AE8;
extern s32 gTitleTextureBuffer;
extern u8 titleScreenTexList[];
extern s32 gTitleDirectoryBuffer;
extern s32 gTitleWorkBuffer;
extern s32 CardExit();
extern s32 CardFreeBuffers();
extern s32 TextFree();
extern s32 SoundManagerFree();
extern void TitleHeapFree();
extern s32 TitleIsDebugMode();

void TitleShutdown(void) {
    **(volatile s32 **)0x104010 = 0;
    /* matching quirk: this slot read through an s32 */
    ((void (*)(s32)) (*((s32 *) 0x100A3C)))(0);
    (*(void (**)(u8 *))njReleaseTextureSlot)(titleScreenTexList);
    CardFreeBuffers();
    (*(void (**)(s32))memFreeSlot)(gTitleWorkBuffer);
    TitleHeapFree(gTitleTextureBuffer);
    TitleHeapFree(gArchiveDirectory);
    TitleHeapFree(gTitleDirectoryBuffer);
    func_00258FB8();
    IpPanelUpdate();
    TextFree(1);
    CardExit();
    SoundManagerFree();
    syMallocStat(&D_00187AD8, &D_00187ADC);
    D_00187AE0 = njCalcTexture(0);
    D_00187AE8 = njCalcTexture(2);
    D_00187AE4 = njCalcTexture(1);
    if (TitleIsDebugMode() != 0) {
        if (((((D_00187AD8 != D_00187AC4) || (D_00187ADC != D_00187AC8)) || (D_00187AE0 != D_00187ACC)) || (D_00187AE8 != D_00187AD4)) || (D_00187AE4 != D_00187AD0)) {
            for (;;) {
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20003, STR_0018CA90, D_00187AC4, D_00187AD8);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20004, STR_0018CAB0, D_00187AC8, D_00187ADC);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20005, STR_0018CAD0, D_00187ACC, D_00187AE0);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20006, STR_0018CAF0, D_00187AD4, D_00187AE8);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20007, STR_0018CB10, D_00187AD0, D_00187AE4);
                vmsLcdUpdateBoot();
                njWaitVSync();
            }
        }
    }
}
